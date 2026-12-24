/*
 *  ██████╗ ██████╗ ██╗███╗   ██╗
 * ██╔═══██╗██╔══██╗██║████╗  ██║
 * ██║   ██║██║  ██║██║██╔██╗ ██║
 * ██║   ██║██║  ██║██║██║╚██╗██║
 * ╚██████╔╝██████╔╝██║██║ ╚████║
 *  ╚═════╝ ╚═════╝ ╚═╝╚═╝  ╚═══╝
 *
 * Copyright (C) 2026 Réda Chérif-Touil
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */


#ifndef ODIN_STOP_MESSAGE_HPP
#define ODIN_STOP_MESSAGE_HPP

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#ifdef ODIN_LIBRETRO
#include <csetjmp>
#include <cstring>
#include <exception>
#include <string>
#endif

namespace odin {

#ifdef ODIN_LIBRETRO
/* In the libretro core the process is the frontend's: what stops Odin goes
 * back to the last call of the core made through stoppable, on the same
 * thread. A jump and not an exception: the machine stops in functions called
 * from the code its processors are translated to, which an exception cannot
 * unwind. No destructor runs on the way, so what was at work is not to be
 * used nor destroyed after. */
struct StopPoint {
	std::jmp_buf back;
	char text[1024];
};
inline thread_local StopPoint *stop_point = nullptr;

/* With no unwinding on Windows (a null frame) and no signal mask elsewhere */
#if defined(_WIN64)
#define ODIN_SETJMP(back) _setjmp(back, nullptr)
#define ODIN_LONGJMP(back) longjmp(back, 1)
#elif defined(_WIN32)
#define ODIN_SETJMP(back) setjmp(back)
#define ODIN_LONGJMP(back) longjmp(back, 1)
#else
#define ODIN_SETJMP(back) _setjmp(back)
#define ODIN_LONGJMP(back) _longjmp(back, 1)
#endif

/* Whether the work was done; if not, why it stopped */
template <class Work>
bool
stoppable(Work &&work, std::string &why)
{
	StopPoint here;
	StopPoint *const before = stop_point;

	here.text[0] = 0;
	if (ODIN_SETJMP(here.back)) {
		stop_point = before;
		why = here.text;
		return false;
	}
	stop_point = &here;
	try {
		work();
	} catch (const std::exception &error) {
		stop_point = before;
		why = error.what();
		return false;
	}
	stop_point = before;
	return true;
}
#endif

/* The end of Odin, why already said on stderr: of the process, or in the
 * libretro core of the work it was called for (stoppable) */
[[noreturn]] inline void
stop_here([[maybe_unused]] const char *text)
{
#ifdef ODIN_LIBRETRO
	if (StopPoint *const point = stop_point) {
		std::strncpy(point->text, text, sizeof(point->text) - 1);
		point->text[sizeof(point->text) - 1] = 0;
		ODIN_LONGJMP(point->back);
	}
#endif
	std::abort();
}

/* What a board says when it cannot go on, before Odin quits (stop_fatal):
 * the application shows it to the player when it set where to */
using StopMessage = void (*)(const char *text);
inline StopMessage stop_message = nullptr;

/* The emulated machine cannot go on: why, on stderr after "FATAL: " and in
 * the stop message, then Odin stops */
[[noreturn]] inline void stop_fatal(const char *fmt, ...) __attribute__((format(printf, 1, 2)));

[[noreturn]] inline void
stop_fatal(const char *fmt, ...)
{
	char text[1024];
	va_list args;

	va_start(args, fmt);
	std::vsnprintf(text, sizeof(text), fmt, args);
	va_end(args);
	std::fprintf(stderr, "FATAL: %s\n", text);
	std::fflush(stderr);
	if (stop_message)
		stop_message(text);
	stop_here(text);
}

} /* namespace odin */

#endif /* ODIN_STOP_MESSAGE_HPP */
