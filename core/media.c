// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

#include "media.h"
#include "log.h"
#include "platform.h"
#include "validate.h"
#include "hash.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifdef _WIN32
#	include <direct.h>
#	include <windows.h>
#	define MKDIR(p) _mkdir(p)
#	define rmdir _rmdir
#else
#	include <unistd.h>
#	define MKDIR(p) mkdir(p, 0700)
#endif

#ifdef VDREAM_HAVE_ARCHIVE
#	include <archive.h>
#	include <archive_entry.h>
#endif

static const char* const s_archiveExt[] = {".zip", ".7z",  ".rar", ".tar", ".gz",  ".tgz", ".bz2", ".tbz2",
										   ".xz",  ".txz", ".zst", ".lz",  ".lzma", ".cab", ".z",   NULL};

#define MAX_TRACKED 256
static char s_temp[MAX_TRACKED][1024]; /* extracted files, in creation order */
static int	s_ntemp;
static char s_dirs[MAX_TRACKED][1024];
static int	s_ndirs;
static char s_root[1024];
static struct /* the archive the extracted files came from, and what was chosen in it */
{
	char path[1024], out[1024];
	long long size, mtime;
	Console console;
} s_last;

const char* Media_ArchiveExtensions(void)
{
	return "*.zip *.7z *.rar *.tar *.gz *.tgz *.bz2 *.xz *.zst *.lz *.lzma *.cab";
}

const char* Media_GameExtensions(Console console)
{
	switch (console)
	{
	case CONSOLE_VFLASH:
		return "*.cue *.bin *.iso *.img *.chd";
	case CONSOLE_VSMILE:
	case CONSOLE_VSMILEBABY:
		return "*.bin *.rom *.vsm";
	default:
		return "*.bin *.rom *.vsm *.cue *.iso *.img *.chd";
	}
}

static const char* Ext(const char* path)
{
	const char* dot = strrchr(path, '.');
	const char* sl	= strrchr(path, '/');
#ifdef _WIN32
	const char* bs = strrchr(path, '\\');
	if (bs && (!sl || bs > sl))
		sl = bs;
#endif
	return (dot && (!sl || dot > sl)) ? dot : "";
}

bool Media_IsArchive(const char* path)
{
	const char* e = Ext(path);
	for (int i = 0; s_archiveExt[i]; i++)
		if (!strcasecmp(e, s_archiveExt[i]))
			return true;
	return false;
}

const char* Media_StatusText(MediaStatus s)
{
	switch (s)
	{
	case MEDIA_OK:
		return "OK";
	case MEDIA_NOT_FOUND:
		return "The file could not be opened.";
	case MEDIA_NOTHING_USEFUL:
		return "The archive does not contain a game for this console.";
	case MEDIA_EXTRACT_FAILED:
		return "The archive could not be extracted. It may be corrupt, password protected or the disk is full.";
	case MEDIA_UNSUPPORTED:
		return "This build was compiled without archive support.";
	}
	return "";
}

static FILE* FileOpen(const char* utf8, const char* mode)
{
	return fopen(utf8, mode);
}

static bool IsDir(const char* p)
{
	struct stat st;
	return stat(p, &st) == 0 && (st.st_mode & S_IFDIR);
}

static void MakeDirs(const char* path)
{
	char tmp[1024];
	size_t n = strlen(path);

	if (n >= sizeof tmp)
		return;
	memcpy(tmp, path, n + 1);
	for (size_t i = 1; i < n; i++)
		if (tmp[i] == '/' || tmp[i] == '\\')
		{
			char c = tmp[i];
			tmp[i] = 0;
			if (!IsDir(tmp) && MKDIR(tmp) == 0 && s_ndirs < MAX_TRACKED)
				snprintf(s_dirs[s_ndirs++], sizeof s_dirs[0], "%s", tmp);
			tmp[i] = c;
		}
	if (!IsDir(tmp) && MKDIR(tmp) == 0 && s_ndirs < MAX_TRACKED)
		snprintf(s_dirs[s_ndirs++], sizeof s_dirs[0], "%s", tmp);
}

void Media_Cleanup(void)
{
	for (int i = s_ntemp - 1; i >= 0; i--)
		remove(s_temp[i]);
	for (int i = s_ndirs - 1; i >= 0; i--)
		rmdir(s_dirs[i]);
	if (*s_root)
		rmdir(s_root);
	s_ntemp = s_ndirs = 0;
	s_root[0]		  = 0;
	s_last.path[0]	  = 0;
}

static bool MakeRoot(void)
{
	const char* t;
	char		base[700];

	if (*s_root)
		return true;
#ifdef _WIN32
	{
		char buf[MAX_PATH];
		DWORD n = GetTempPathA(sizeof buf, buf);
		if (!n || n >= sizeof buf)
			return false;
		for (DWORD i = 0; i < n; i++)
			if (buf[i] == '\\')
				buf[i] = '/';
		snprintf(base, sizeof base, "%s", buf);
		t = base;
	}
	snprintf(s_root, sizeof s_root, "%svdream-%lu", t, (unsigned long)GetCurrentProcessId());
#else
	t = getenv("TMPDIR");
	snprintf(base, sizeof base, "%s/", t && *t ? t : "/tmp");
	snprintf(s_root, sizeof s_root, "%svdream-%ld", base, (long)getpid());
#endif
	MakeDirs(s_root);
	return IsDir(s_root);
}

/* Archive paths are untrusted: refuse absolute paths, drive letters and "..". */
static bool SafeName(const char* name)
{
	if (!*name || name[0] == '/' || name[0] == '\\' || (isalpha((unsigned char)name[0]) && name[1] == ':'))
		return false;
	for (const char* p = name; *p; p++)
		if ((p == name || p[-1] == '/' || p[-1] == '\\') && p[0] == '.' && p[1] == '.' &&
			(p[2] == '/' || p[2] == '\\' || !p[2]))
			return false;
	return true;
}

typedef enum
{
	KIND_NONE,
	KIND_ROM,  /* .bin .rom .vsm */
	KIND_CUE,
	KIND_CHD,
	KIND_ISO, /* .iso .img */
	KIND_BIN  /* .bin that may belong to a cue */
} Kind;

static Kind Classify(Console console, const char* name)
{
	const char* e = Ext(name);

	if (console == CONSOLE_VFLASH)
	{
		if (!strcasecmp(e, ".cue"))
			return KIND_CUE;
		if (!strcasecmp(e, ".chd"))
			return KIND_CHD;
		if (!strcasecmp(e, ".iso") || !strcasecmp(e, ".img"))
			return KIND_ISO;
		if (!strcasecmp(e, ".bin"))
			return KIND_BIN;
		return KIND_NONE;
	}
	if (!strcasecmp(e, ".bin") || !strcasecmp(e, ".rom") || !strcasecmp(e, ".vsm"))
		return KIND_ROM;
	return KIND_NONE;
}

#ifdef VDREAM_HAVE_ARCHIVE

typedef struct
{
	char	 out[1024]; /* where it was extracted */
	char	 name[512]; /* path inside the archive */
	Kind	 kind;
	long long size;
} Extracted;

/* Copies the current entry's data to disk. */
static bool ExtractEntry(struct archive* a, const char* dest, long long* size)
{
	FILE*	f = FileOpen(dest, "wb");
	static char buf[1 << 20];
	la_ssize_t n;
	long long  total = 0;

	if (!f)
		return false;
	while ((n = archive_read_data(a, buf, sizeof buf)) > 0)
	{
		if (fwrite(buf, 1, (size_t)n, f) != (size_t)n)
		{
			fclose(f);
			return false;
		}
		total += n;
		Hash_Busy();
	}
	if (fclose(f) != 0 || n < 0)
		return false;
	*size = total;
	return true;
}

static bool KnownFile(Console console, const char* file)
{
	char	 sha1[41];
	uint32_t crc;

	return Hash_File(file, sha1, &crc, NULL) && Validate_IsKnown(console, sha1, true, crc);
}

static MediaStatus ResolveArchive(Console console, const char* path, char* out, size_t outSize)
{
	struct archive*		 a = archive_read_new();
	struct archive_entry* e;
	Extracted			 found[64];
	int					 nfound = 0;
	long long			 budget = 8ll << 30; /* never write more than 8 GiB */
	MediaStatus			 result = MEDIA_NOTHING_USEFUL;
	bool				 wantAll = console == CONSOLE_VFLASH;
	bool				 started = false;

	if (!a)
		return MEDIA_EXTRACT_FAILED;
	archive_read_support_filter_all(a);
	archive_read_support_format_all(a);
	archive_read_support_format_raw(a);
	if (archive_read_open_filename(a, path, 1 << 16) != ARCHIVE_OK)
	{
		Log_Warn("Media", "%s: %s", path, archive_error_string(a));
		archive_read_free(a);
		return MEDIA_NOT_FOUND;
	}

	while (archive_read_next_header(a, &e) == ARCHIVE_OK)
	{
		const char* name = archive_entry_pathname(e);
		Kind		kind;
		char		dest[1024];

		if (archive_entry_filetype(e) != AE_IFREG || !name)
			continue;
		/* A bare .gz/.xz has no useful entry name: it stands for the file inside. */
		if (!strcmp(name, "data"))
			name = console == CONSOLE_VFLASH ? "data.bin" : "data.bin";
		kind = Classify(console, name);
		if (kind == KIND_NONE || !SafeName(name))
			continue;
		if (!wantAll && archive_entry_size_is_set(e) && archive_entry_size(e) > (la_int64_t)ROM_MAX_BYTES)
			continue;
		if (!started)
		{
			/* what an earlier archive left goes only once this one has something to unpack */
			Media_Cleanup();
			started = true;
			if (!MakeRoot())
			{
				result = MEDIA_EXTRACT_FAILED;
				goto done;
			}
		}
		if (nfound >= 64 || s_ntemp >= MAX_TRACKED - 1)
			break;
		/* V.Flash: keep the sub-folders so a cue finds its bins. V.Smile: flat. */
		if (wantAll)
			snprintf(dest, sizeof dest, "%s/%s", s_root, name);
		else
		{
			const char* base = strrchr(name, '/');
			snprintf(dest, sizeof dest, "%s/%d_%s", s_root, nfound, base ? base + 1 : name);
		}
		for (char* p = dest; *p; p++)
			if (*p == '\\')
				*p = '/';
		{
			char dir[1024];
			char* sl;
			snprintf(dir, sizeof dir, "%s", dest);
			sl = strrchr(dir, '/');
			if (sl)
			{
				*sl = 0;
				MakeDirs(dir);
			}
		}
		{
			long long sz  = 0;
			Extracted* x = &found[nfound];

			snprintf(s_temp[s_ntemp++], sizeof s_temp[0], "%s", dest);
			if (!ExtractEntry(a, dest, &sz))
			{
				Log_Warn("Media", "extracting %s failed: %s", name, archive_error_string(a));
				result = MEDIA_EXTRACT_FAILED;
				goto done;
			}
			budget -= sz;
			if (budget < 0)
			{
				result = MEDIA_EXTRACT_FAILED;
				goto done;
			}
			snprintf(x->out, sizeof x->out, "%s", dest);
			snprintf(x->name, sizeof x->name, "%s", name);
			x->kind = kind;
			x->size = sz;
			nfound++;
		}
	}

	{
		/* Choose. V.Flash prefers a cue sheet, then a CHD, then an ISO, then a bin.
		 * Among equals a file whose hash is on the list wins, then the biggest. */
		static const Kind order_flash[] = {KIND_CUE, KIND_CHD, KIND_ISO, KIND_BIN};
		static const Kind order_smile[] = {KIND_ROM};
		const Kind*		  order		  = wantAll ? order_flash : order_smile;
		int				  norder	  = wantAll ? 4 : 1;
		int				  best		  = -1;

		for (int k = 0; k < norder && best < 0; k++)
		{
			int cand = -1;
			for (int i = 0; i < nfound; i++)
			{
				if (found[i].kind != order[k])
					continue;
				if (cand < 0)
					cand = i;
				else
				{
					bool a_known = KnownFile(console, found[cand].out);
					bool b_known = KnownFile(console, found[i].out);
					if ((b_known && !a_known) || (b_known == a_known && found[i].size > found[cand].size))
						cand = i;
				}
			}
			best = cand;
		}
		if (best >= 0)
		{
			snprintf(out, outSize, "%s", found[best].out);
			result = MEDIA_OK;
		}
	}
done:
	archive_read_free(a);
	if (result != MEDIA_OK && started)
		Media_Cleanup();
	return result;
}
#endif /* VDREAM_HAVE_ARCHIVE */

MediaStatus Media_Resolve(Console console, const char* path, char* out, size_t outSize)
{
	FILE* f;

	if (!path || !*path)
		return MEDIA_NOT_FOUND;
	f = FileOpen(path, "rb");
	if (!f)
		return MEDIA_NOT_FOUND;
	fclose(f);
	if (Media_IsArchive(path))
	{
#ifdef VDREAM_HAVE_ARCHIVE
		struct stat st;
		MediaStatus status;

		if (stat(path, &st) != 0)
			return MEDIA_NOT_FOUND;
		if (*s_last.path && s_last.console == console && !strcmp(s_last.path, path) && s_last.size == (long long)st.st_size &&
			s_last.mtime == (long long)st.st_mtime && stat(s_last.out, &st) == 0)
		{
			snprintf(out, outSize, "%s", s_last.out);
			return MEDIA_OK;
		}
		status = ResolveArchive(console, path, out, outSize);
		if (status == MEDIA_OK)
		{
			snprintf(s_last.path, sizeof s_last.path, "%s", path);
			snprintf(s_last.out, sizeof s_last.out, "%s", out);
			s_last.size	   = (long long)st.st_size;
			s_last.mtime   = (long long)st.st_mtime;
			s_last.console = console;
		}
		return status;
#else
		return MEDIA_UNSUPPORTED;
#endif
	}
	snprintf(out, outSize, "%s", path);
	return MEDIA_OK;
}
