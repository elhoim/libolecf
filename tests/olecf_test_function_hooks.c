/*
 * Function hooks for testing
 *
 * Copyright (C) 2008-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#if defined( HAVE_TIME_H )
#include <time.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define OLECF_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>
#include <stdarg.h>

#if defined( OLECF_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef OLECF_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "olecf_test_function_hooks.h"

#if defined( OLECF_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*olecf_test_real_vfprintf)( FILE *, const char *, va_list ) = NULL;
int olecf_test_fprintf_attempts_before_fail                             = -1;

/* Custom fprintf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of characters printed or -1 on error
 */
int fprintf(
     FILE *stream,
     const char *format,
     ... )
{
	va_list argument_list;

	int result = 0;

	if( olecf_test_real_vfprintf == NULL )
	{
		olecf_test_real_vfprintf = dlsym(
		                            RTLD_NEXT,
		                            "vfprintf" );

		if( olecf_test_real_vfprintf == NULL )
		{
			return( -1 );
		}
	}
	if( olecf_test_fprintf_attempts_before_fail == 0 )
	{
		olecf_test_fprintf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( olecf_test_fprintf_attempts_before_fail > 0 )
	{
		olecf_test_fprintf_attempts_before_fail--;
	}
	va_start(
	 argument_list,
	 format );

	result = olecf_test_real_vfprintf(
	          stream,
	          format,
	          argument_list );

	va_end(
	 argument_list );

	return( result );
}

static int (*olecf_test_real_fclose)( FILE * ) = NULL;
int olecf_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( olecf_test_real_fclose == NULL )
	{
		olecf_test_real_fclose = dlsym(
		                          RTLD_NEXT,
		                          "fclose" );

		if( olecf_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( olecf_test_fclose_attempts_before_fail == 0 )
	{
		olecf_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( olecf_test_fclose_attempts_before_fail > 0 )
	{
		olecf_test_fclose_attempts_before_fail--;
	}
	return( olecf_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*olecf_test_sighandler_t)( int );

static olecf_test_sighandler_t (*olecf_test_real_signal)( int, olecf_test_sighandler_t ) = NULL;
int olecf_test_signal_attempts_before_fail                                              = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
olecf_test_sighandler_t signal(
                         int signum,
                         olecf_test_sighandler_t handler )
{
	if( olecf_test_real_signal == NULL )
	{
		olecf_test_real_signal = dlsym(
		                          RTLD_NEXT,
		                          "signal" );

		if( olecf_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( olecf_test_signal_attempts_before_fail == 0 )
	{
		olecf_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( olecf_test_signal_attempts_before_fail > 0 )
	{
		olecf_test_signal_attempts_before_fail--;
	}
	return( olecf_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */

#if defined( HAVE_CLOSE )

static int (*olecf_test_real_close)( int ) = NULL;
int olecf_test_close_attempts_before_fail = -1;

/* Custom close for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or -1 on error
 */
int close(
     int file_descriptor )
{
	if( olecf_test_real_close == NULL )
	{
		olecf_test_real_close = dlsym(
		                              RTLD_NEXT,
		                              "close" );

		if( olecf_test_real_close == NULL )
		{
			return( -1 );
		}
	}
	if( olecf_test_close_attempts_before_fail == 0 )
	{
		olecf_test_close_attempts_before_fail = -1;

		/* The descriptor is released, like close does when it reports an error
		 */
		(void) olecf_test_real_close(
		         file_descriptor );

		return( -1 );
	}
	else if( olecf_test_close_attempts_before_fail > 0 )
	{
		olecf_test_close_attempts_before_fail--;
	}
	return( olecf_test_real_close(
	         file_descriptor ) );
}

#endif /* defined( HAVE_CLOSE ) */

#if defined( HAVE_UNISTD_H )

static ssize_t (*olecf_test_real_write)( int, const void *, size_t ) = NULL;
int olecf_test_write_attempts_before_fail = -1;

/* Custom write for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the number of bytes written or -1 on error
 */
ssize_t write(
     int file_descriptor,
     const void *buffer,
     size_t size )
{
	if( olecf_test_real_write == NULL )
	{
		olecf_test_real_write = dlsym(
		                              RTLD_NEXT,
		                              "write" );

		if( olecf_test_real_write == NULL )
		{
			return( -1 );
		}
	}
	if( olecf_test_write_attempts_before_fail == 0 )
	{
		olecf_test_write_attempts_before_fail = -1;

		return( -1 );
	}
	else if( olecf_test_write_attempts_before_fail > 0 )
	{
		olecf_test_write_attempts_before_fail--;
	}
	return( olecf_test_real_write(
	         file_descriptor,
	         buffer,
	         size ) );
}

#endif /* defined( HAVE_UNISTD_H ) */

#if defined( HAVE_SETVBUF )

static int (*olecf_test_real_setvbuf)( FILE *, char *, int, size_t ) = NULL;
int olecf_test_setvbuf_attempts_before_fail = -1;

/* Custom setvbuf for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or non-zero on error
 */
int setvbuf(
     FILE *stream,
     char *buffer,
     int mode,
     size_t size )
{
	if( olecf_test_real_setvbuf == NULL )
	{
		olecf_test_real_setvbuf = dlsym(
		                                RTLD_NEXT,
		                                "setvbuf" );

		if( olecf_test_real_setvbuf == NULL )
		{
			return( -1 );
		}
	}
	if( olecf_test_setvbuf_attempts_before_fail == 0 )
	{
		olecf_test_setvbuf_attempts_before_fail = -1;

		return( -1 );
	}
	else if( olecf_test_setvbuf_attempts_before_fail > 0 )
	{
		olecf_test_setvbuf_attempts_before_fail--;
	}
	return( olecf_test_real_setvbuf(
	         stream,
	         buffer,
	         mode,
	         size ) );
}

#endif /* defined( HAVE_SETVBUF ) */

#if defined( HAVE_CLOCK_GETTIME )

/* With a 64-bit time_t on a 32-bit platform glibc redirects clock_gettime to another symbol
 */
#if defined( __USE_TIME_BITS64 ) && defined( __TIMESIZE ) && ( __TIMESIZE == 32 )
#define OLECF_TEST_CLOCK_GETTIME_SYMBOL	"__clock_gettime64"
#else
#define OLECF_TEST_CLOCK_GETTIME_SYMBOL	"clock_gettime"
#endif

static int (*olecf_test_real_clock_gettime)( clockid_t, struct timespec * ) = NULL;
int olecf_test_clock_gettime_attempts_before_fail = -1;

/* Custom clock_gettime for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 if successful or -1 on error
 */
int clock_gettime(
     clockid_t clock_identifier,
     struct timespec *time_structure )
{
	if( olecf_test_real_clock_gettime == NULL )
	{
		olecf_test_real_clock_gettime = dlsym(
		                                      RTLD_NEXT,
		                                      OLECF_TEST_CLOCK_GETTIME_SYMBOL );

		if( olecf_test_real_clock_gettime == NULL )
		{
			return( -1 );
		}
	}
	if( olecf_test_clock_gettime_attempts_before_fail == 0 )
	{
		olecf_test_clock_gettime_attempts_before_fail = -1;

		return( -1 );
	}
	else if( olecf_test_clock_gettime_attempts_before_fail > 0 )
	{
		olecf_test_clock_gettime_attempts_before_fail--;
	}
	return( olecf_test_real_clock_gettime(
	         clock_identifier,
	         time_structure ) );
}

#endif /* defined( HAVE_CLOCK_GETTIME ) */

#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */
