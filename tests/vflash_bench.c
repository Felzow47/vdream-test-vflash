// SPDX-FileCopyrightText: 2025-2026 FODSOFT. Neo Fodere de Frutos
// SPDX-License-Identifier: GPL-3.0+

/* Runs a V.Flash disc with no window, as fast as the host can, and reports the
 * time each frame takes and a hash of all pictures and sound, so a speed-up can
 * be told apart from a change of behaviour. Run it without arguments for help. */
#include "core.h"
#include "log.h"
#include "threads.h"
#include "trace.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#	include <windows.h>
#else
#	include <time.h>
#endif

#define MAX_FRAMES 200000
#define WINDOW 600

static double Now(void)
{
#ifdef _WIN32
	LARGE_INTEGER f, c;

	QueryPerformanceFrequency(&f);
	QueryPerformanceCounter(&c);
	return (double)c.QuadPart * 1000.0 / (double)f.QuadPart;
#else
	struct timespec ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
#endif
}

static double CpuMs(void)
{
#ifdef _WIN32
	FILETIME c, e, k, u;

	GetProcessTimes(GetCurrentProcess(), &c, &e, &k, &u);
	return (double)(((uint64_t)k.dwHighDateTime << 32 | k.dwLowDateTime) +
					((uint64_t)u.dwHighDateTime << 32 | u.dwLowDateTime)) / 1e4;
#else
	struct timespec ts;

	clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
	return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1e6;
#endif
}

static uint64_t Hash(uint64_t h, const void* data, size_t bytes)
{
	const uint8_t* p = data;

	for (; bytes >= 8; bytes -= 8, p += 8)
	{
		uint64_t v;

		memcpy(&v, p, 8);
		h = (h ^ v) * 0x9E3779B97F4A7C15ull;
		h ^= h >> 32;
	}
	while (bytes--)
		h = (h ^ *p++) * 0x100000001B3ull;
	return h;
}

static int CompareDouble(const void* a, const void* b)
{
	double x = *(const double*)a, y = *(const double*)b;

	return ((x > y) - (x < y));
}

static void SavePicture(const char* prefix, int frame)
{
	Frame f = Core_GetFrame();
	char path[1024];
	FILE* out;
	uint8_t head[54] = {'B', 'M'};
	uint32_t v[] = {54 + f.width * f.height * 4, 0, 54, 40, f.width, 0u - f.height, 1 | 32u << 16};

	snprintf(path, sizeof(path), "%s%06d.bmp", prefix, frame);
	out = fopen(path, "wb");
	if (!out)
		return;
	memcpy(head + 2, v, sizeof(v));
	fwrite(head, 1, sizeof(head), out);
	for (uint32_t i = 0; i < f.width * f.height; i++)
	{
		uint32_t p = f.pixels[i];

		p = (p & 0xff00ff00u) | (p >> 16 & 0xff) | (p & 0xff) << 16;
		fwrite(&p, 4, 1, out);
	}
	fclose(out);
}

/* "120-130:256,200-:1": holds the button mask over a range of frames. */
static uint32_t InputAt(const char* script, int frame)
{
	uint32_t mask = 0;

	while (script && *script)
	{
		char* end;
		long from = strtol(script, &end, 10), to = from;

		if (*end == '-')
			to = end[1] == ':' ? (++end, MAX_FRAMES) : strtol(end + 1, &end, 10);
		if (*end != ':')
			break;
		if (frame >= from && frame <= to)
			mask |= (uint32_t)strtoul(end + 1, &end, 10);
		else
			strtoul(end + 1, &end, 10);
		script = *end == ',' ? end + 1 : NULL;
	}
	return mask;
}

int main(int argc, char** argv)
{
	const char *bios = NULL, *disc = NULL, *data = "", *input = NULL, *shots = NULL, *load = NULL, *save = NULL;
	const char* renderer = "software";
	int frames = 1800, threads = 0, every = 300, res = 1, discSpeed = 4;
	bool interpreter = false, detect = false;
	static double ms[MAX_FRAMES];
	static int16_t sound[4096 * 2];
	uint64_t picture = 0, audio = 0;
	uint64_t samples = 0;
	double t0, cpu0, winCpu, total = 0;
	int slow = 0;

	for (int i = 1; i + 1 < argc; i += 2)
	{
		const char *k = argv[i], *v = argv[i + 1];

		if (!strcmp(k, "-bios")) bios = v;
		else if (!strcmp(k, "-disc")) disc = v;
		else if (!strcmp(k, "-data")) data = v;
		else if (!strcmp(k, "-frames")) frames = atoi(v);
		else if (!strcmp(k, "-threads")) threads = atoi(v);
		else if (!strcmp(k, "-renderer")) renderer = v;
		else if (!strcmp(k, "-res")) res = atoi(v);
		else if (!strcmp(k, "-discspeed")) discSpeed = atoi(v);
		else if (!strcmp(k, "-input")) input = v;
		else if (!strcmp(k, "-shots")) shots = v;
		else if (!strcmp(k, "-every")) every = atoi(v);
		else if (!strcmp(k, "-load")) load = v;
		else if (!strcmp(k, "-save")) save = v;
		else if (!strcmp(k, "-trace")) Trace_SetMask((uint32_t)strtoul(v, NULL, 0));
		else if (!strcmp(k, "-interpreter")) interpreter = atoi(v) != 0;
		else if (!strcmp(k, "-detect")) detect = atoi(v) != 0;
	}
	if (!bios || !disc)
	{
		fprintf(stderr, "vflash_bench -bios 70004.bin -disc game [-data dir/] [-frames n] [-threads n]\n"
						"  [-renderer name] [-res n] [-discspeed n] [-input from-to:mask,...] [-shots prefix] [-every n]\n"
						"  [-load state] [-save state] [-interpreter 1] [-trace mask] [-detect 1]\n");
		return 2;
	}
	if (frames > MAX_FRAMES)
		frames = MAX_FRAMES;
	Log_Init();
	Core_Init(CONSOLE_VFLASH);
	Core_SetDataDir(data);
	Core_SetHomebrew(true);
	Threads_Init((uint32_t)threads);
	Core_SetCpuMode(interpreter ? CPUMODE_INTERPRETER : CPUMODE_JIT);
	Core_SetDspMode(interpreter ? CPUMODE_INTERPRETER : CPUMODE_JIT);
	if (Core_SetRasterizer(Rasterizer_FromName(renderer, RASTERIZER_SOFTWARE), "") !=
		Rasterizer_FromName(renderer, RASTERIZER_SOFTWARE))
		fprintf(stderr, "renderer %s is not available\n", renderer);
	Core_SetInternalResolution((uint32_t)res);
	Core_SetDiscSpeed(discSpeed);
	t0 = Now();
	{
		CoreStatus status;

		if (detect)
		{
			/* the whole way a front-end goes: console detection and the list of known games */
			Console used;

			Core_Shutdown();
			Core_SetHomebrew(false);
			Core_SetBiosConfig(CONSOLE_VFLASH, bios, true);
			status = Core_OpenGameAuto(CONSOLE_VFLASH, disc, true, true, &used);
		}
		else
			status = Core_OpenGame(disc, bios, true);

		if (status != CORE_OK)
		{
			fprintf(stderr, "%s\n", Core_StatusText(status));
			return 1;
		}
	}
	printf("open %.0f ms\n", Now() - t0);
	if (load && Core_LoadState(load) != STATE_OK)
	{
		fprintf(stderr, "cannot load %s\n", load);
		return 1;
	}
	winCpu = cpu0 = CpuMs();
	for (int i = 0; i < frames; i++)
	{
		uint32_t n;
		Frame f;

		Core_SetInput(InputAt(input, i));
		t0 = Now();
		Core_RunFrame();
		n = Core_GetAudio(sound, 4096);
		ms[i] = Now() - t0;
		total += ms[i];
		slow += ms[i] > 1000.0 / 60;
		f = Core_GetFrame();
		picture = Hash(picture, f.pixels, (size_t)f.width * f.height * 4);
		audio = Hash(audio, sound, (size_t)n * 4);
		samples += n;
		if (shots && i % every == 0)
			SavePicture(shots, i);
		if ((i + 1) % WINDOW == 0 || i + 1 == frames)
		{
			int from = i / WINDOW * WINDOW, count = i + 1 - from;
			static double sorted[WINDOW];
			double sum = 0, cpu = CpuMs();

			memcpy(sorted, ms + from, (size_t)count * sizeof(double));
			qsort(sorted, (size_t)count, sizeof(double), CompareDouble);
			for (int k = 0; k < count; k++)
				sum += sorted[k];
			printf("%6d-%-6d avg %6.2f  p50 %6.2f  p99 %6.2f  max %6.2f ms  cpu %6.2f ms/frame  pic %016llx snd %016llx\n",
				   from, i, sum / count, sorted[count / 2], sorted[count * 99 / 100], sorted[count - 1],
				   (cpu - winCpu) / count, (unsigned long long)picture, (unsigned long long)audio);
			fflush(stdout);
			winCpu = cpu;
		}
	}
	printf("total %d frames, %.1f fps, cpu %.2f ms/frame, %d frames over 16.7 ms, %.2f s of sound\n", frames,
		   frames * 1000.0 / total, (CpuMs() - cpu0) / frames, slow, (double)samples / Core_GetSampleRate());
	if (save && Core_SaveState(save) != STATE_OK)
		fprintf(stderr, "cannot save %s\n", save);
	Core_Shutdown();
	Threads_Shutdown();
	return 0;
}
