/*
 * Tools main functions test program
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
#include <file_stream.h>
#include <memory.h>
#include <types.h>

/* Note that HAVE_FCNTL_H is not defined when libcfile is used as a shared library
 */
#include <fcntl.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#if defined( HAVE_UNISTD_H )
#include <unistd.h>
#endif

#include "olecf_test_data.h"
#include "olecf_test_function_hooks.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../olecftools/mount_handle.h"

/* The main functions of the tools are tested by including their source with the main function renamed
 */
#if defined( __GNUC__ ) && !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && !defined( __APPLE__ ) && !defined( LIBOLECF_DLL_IMPORT )
#define HAVE_OLECF_TEST_TOOLS_PROGRAMS	1

/* olecfmount can only be tested without FUSE 2, for which no test replacement functions exist
 */
#if !defined( HAVE_LIBFUSE ) && !defined( HAVE_LIBOSXFUSE )
#define HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT	1
#endif

#include "../olecftools/info_handle.h"

/* The tools do not free all values on all of their error paths, which is not a problem
 * for a process that exits, but these wrapper functions prevent the test from leaking memory
 */
static int olecf_test_tools_programs_info_handle_free(
            info_handle_t **info_handle,
            libcerror_error_t **error )
{
	if( ( info_handle != NULL )
	 && ( *info_handle != NULL )
	 && ( ( *info_handle )->root_item != NULL ) )
	{
		(void) libolecf_item_free(
		        &( ( *info_handle )->root_item ),
		        NULL );
	}
	return( info_handle_free(
	         info_handle,
	         error ) );
}

static int olecf_test_tools_programs_mount_handle_free(
            mount_handle_t **mount_handle,
            libcerror_error_t **error )
{
	if( ( mount_handle != NULL )
	 && ( *mount_handle != NULL ) )
	{
		(void) mount_handle_close(
		        *mount_handle,
		        NULL );
	}
	return( mount_handle_free(
	         mount_handle,
	         error ) );
}

#define info_handle_free olecf_test_tools_programs_info_handle_free
#define main olecfinfo_main
#include "../olecftools/olecfinfo.c"
#undef main
#undef info_handle_free

#define main olecfexport_main
#include "../olecftools/olecfexport.c"
#undef main

#if defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT )

#if defined( HAVE_LIBFUSE3 )

#include "../olecftools/mount_fuse.h"

/* Replacements of the FUSE functions used by olecfmount, so that nothing is mounted
 * The functions are replaced by name, since some are macros or inline functions in certain versions of FUSE 3
 */
static int olecf_test_fuse_opt_add_arg_attempts_before_fail = -1;
static int olecf_test_fuse_new_fail                         = 0;
static int olecf_test_fuse_mount_result                     = 0;
static int olecf_test_fuse_daemonize_result                 = 0;
static int olecf_test_fuse_loop_result                      = 0;
static int olecf_test_fuse_number_of_mounts                 = 0;

static void (*olecf_test_fuse_destroy_function)( void * ) = NULL;

static int olecf_test_fuse_opt_add_arg(
            struct fuse_args *args OLECF_TEST_ATTRIBUTE_UNUSED,
            const char *argument OLECF_TEST_ATTRIBUTE_UNUSED )
{
	OLECF_TEST_UNREFERENCED_PARAMETER( args )
	OLECF_TEST_UNREFERENCED_PARAMETER( argument )

	if( olecf_test_fuse_opt_add_arg_attempts_before_fail == 0 )
	{
		olecf_test_fuse_opt_add_arg_attempts_before_fail = -1;

		return( -1 );
	}
	else if( olecf_test_fuse_opt_add_arg_attempts_before_fail > 0 )
	{
		olecf_test_fuse_opt_add_arg_attempts_before_fail--;
	}
	return( 0 );
}

static void olecf_test_fuse_opt_free_args(
            struct fuse_args *args OLECF_TEST_ATTRIBUTE_UNUSED )
{
	OLECF_TEST_UNREFERENCED_PARAMETER( args )
}

static struct fuse *olecf_test_fuse_new(
            struct fuse_args *args OLECF_TEST_ATTRIBUTE_UNUSED,
            const struct fuse_operations *operations,
            size_t operations_size OLECF_TEST_ATTRIBUTE_UNUSED,
            void *private_data OLECF_TEST_ATTRIBUTE_UNUSED )
{
	OLECF_TEST_UNREFERENCED_PARAMETER( args )
	OLECF_TEST_UNREFERENCED_PARAMETER( operations_size )
	OLECF_TEST_UNREFERENCED_PARAMETER( private_data )

	if( olecf_test_fuse_new_fail != 0 )
	{
		return( NULL );
	}
	olecf_test_fuse_destroy_function = operations->destroy;

	/* The handle is not dereferenced
	 */
	return( (struct fuse *) 0x12345678UL );
}

static int olecf_test_fuse_mount(
            struct fuse *fuse_handle OLECF_TEST_ATTRIBUTE_UNUSED,
            const char *mount_point OLECF_TEST_ATTRIBUTE_UNUSED )
{
	OLECF_TEST_UNREFERENCED_PARAMETER( fuse_handle )
	OLECF_TEST_UNREFERENCED_PARAMETER( mount_point )

	olecf_test_fuse_number_of_mounts++;

	return( olecf_test_fuse_mount_result );
}

static int olecf_test_fuse_daemonize(
            int foreground OLECF_TEST_ATTRIBUTE_UNUSED )
{
	OLECF_TEST_UNREFERENCED_PARAMETER( foreground )

	return( olecf_test_fuse_daemonize_result );
}

static int olecf_test_fuse_loop(
            struct fuse *fuse_handle OLECF_TEST_ATTRIBUTE_UNUSED )
{
	OLECF_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	return( olecf_test_fuse_loop_result );
}

static void olecf_test_fuse_unmount(
            struct fuse *fuse_handle OLECF_TEST_ATTRIBUTE_UNUSED )
{
	OLECF_TEST_UNREFERENCED_PARAMETER( fuse_handle )
}

static void olecf_test_fuse_destroy(
            struct fuse *fuse_handle OLECF_TEST_ATTRIBUTE_UNUSED )
{
	OLECF_TEST_UNREFERENCED_PARAMETER( fuse_handle )

	if( olecf_test_fuse_destroy_function != NULL )
	{
		olecf_test_fuse_destroy_function(
		 NULL );
	}
}

#undef fuse_opt_add_arg
#define fuse_opt_add_arg olecf_test_fuse_opt_add_arg

#undef fuse_opt_free_args
#define fuse_opt_free_args olecf_test_fuse_opt_free_args

#undef fuse_new
#define fuse_new olecf_test_fuse_new

#undef fuse_mount
#define fuse_mount olecf_test_fuse_mount

#undef fuse_daemonize
#define fuse_daemonize olecf_test_fuse_daemonize

#undef fuse_loop
#define fuse_loop olecf_test_fuse_loop

#undef fuse_unmount
#define fuse_unmount olecf_test_fuse_unmount

#undef fuse_destroy
#define fuse_destroy olecf_test_fuse_destroy

#endif /* defined( HAVE_LIBFUSE3 ) */

#define mount_handle_free olecf_test_tools_programs_mount_handle_free
#define main olecfmount_main
#include "../olecftools/olecfmount.c"
#undef main
#undef mount_handle_free

#endif /* defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT ) */

#endif /* defined( __GNUC__ ) && !defined( WINAPI ) && !defined( __MINGW32__ ) && !defined( __CYGWIN__ ) && !defined( __APPLE__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

#if !defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT )

/* The mount handle used by the mount_fuse functions, which is otherwise defined by olecfmount
 */
mount_handle_t *olecfmount_mount_handle = NULL;

#endif /* !defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT ) */

#if defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS )

/* Runs the main function of a tool, its output on stdout and stderr is discarded
 * Returns the exit status of the tool or -1 on error
 */
static int olecf_test_tools_programs_run(
            int (*main_function)( int, char * const [] ),
            const char **arguments )
{
	char *argument_values[ 16 ];

	int argument_count = 0;
	int exit_status    = 0;
	int null_file      = -1;
	int stderr_copy    = -1;
	int stdout_copy    = -1;

	while( ( argument_count < 15 )
	    && ( arguments[ argument_count ] != NULL ) )
	{
		argument_values[ argument_count ] = (char *) arguments[ argument_count ];

		argument_count++;
	}
	argument_values[ argument_count ] = NULL;

	/* Restart the argument parsing
	 */
#if defined( __GLIBC__ )
	optind = 0;
#else
	optind = 1;
#endif
	fflush(
	 stdout );

	stdout_copy = dup(
	               1 );

	stderr_copy = dup(
	               2 );

	null_file = open(
	             "/dev/null",
	             O_WRONLY );

	if( ( stdout_copy == -1 )
	 || ( stderr_copy == -1 )
	 || ( null_file == -1 )
	 || ( dup2(
	       null_file,
	       1 ) == -1 )
	 || ( dup2(
	       null_file,
	       2 ) == -1 ) )
	{
		exit_status = -1;
	}
	else
	{
		exit_status = main_function(
		               argument_count,
		               argument_values );

		fflush(
		 stdout );
	}
	if( stdout_copy != -1 )
	{
		(void) dup2(
		        stdout_copy,
		        1 );

		close(
		 stdout_copy );
	}
	if( stderr_copy != -1 )
	{
		(void) dup2(
		        stderr_copy,
		        2 );

		close(
		 stderr_copy );
	}
	if( null_file != -1 )
	{
		close(
		 null_file );
	}
	return( exit_status );
}

#if defined( OLECF_TEST_FUNCTION_HOOKS )

/* Runs the main function of a tool with a function that fails on its first call
 * Returns 1 if the tool failed or the function cannot be made to fail on this platform, or 0 if not
 */
static int olecf_test_tools_programs_run_failing(
            int (*main_function)( int, char * const [] ),
            const char **arguments,
            int *attempts_before_fail )
{
	int exit_status = 0;

	*attempts_before_fail = 0;

	exit_status = olecf_test_tools_programs_run(
	               main_function,
	               arguments );

	if( *attempts_before_fail != -1 )
	{
		*attempts_before_fail = -1;

		return( 1 );
	}
	return( exit_status == EXIT_FAILURE );
}

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

/* Removes the files and directories created by exporting a file with a single stream
 */
static void olecf_test_tools_programs_remove_exported_stream(
             void )
{
	(void) remove(
	        "programs_export_test.export/LargeStream/StreamData.bin" );

	(void) rmdir(
	        "programs_export_test.export/LargeStream" );

	(void) rmdir(
	        "programs_export_test.export" );

	(void) remove(
	        "programs_export_test.log" );
}

/* Tests the main function of olecfinfo
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_programs_olecfinfo(
     void )
{
	/* A property set stream with an UTF-16 string that consists of a lone high surrogate
	 */
	uint8_t invalid_string[ 76 ] = {
		0xfe, 0xff, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
		0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x00,
		0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
		0x1f, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0xd8, 0x00, 0x00 };
	uint8_t surrogate[ 2 ]       = { 0x00, 0xd8 };

	const char *arguments[ 16 ];

	int result             = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_failures = 0;
	int test_number        = 0;
#endif

	result = olecf_test_data_write_patched_file(
	          "programs_info_test.olecf",
	          0,
	          surrogate,
	          0 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	arguments[ 0 ] = "olecfinfo";
	arguments[ 1 ] = "-a";
	arguments[ 2 ] = "-v";
	arguments[ 3 ] = "-c";
	arguments[ 4 ] = "invalid";
	arguments[ 5 ] = "programs_info_test.olecf";
	arguments[ 6 ] = NULL;

	result = olecf_test_tools_programs_run(
	          &olecfinfo_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	arguments[ 0 ] = "olecfinfo";
	arguments[ 1 ] = "programs_info_test.olecf";
	arguments[ 2 ] = NULL;

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test with malloc failing, some failures are not fatal, the handle must always be freed
	 */
	number_of_failures = 0;

	for( test_number = 0;
	     test_number < 2048;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = olecf_test_tools_programs_run(
		          &olecfinfo_main,
		          arguments );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		if( result == EXIT_FAILURE )
		{
			number_of_failures++;
		}
		OLECF_TEST_ASSERT_IS_NULL(
		 "olecfinfo_info_handle",
		 olecfinfo_info_handle );
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 2048 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_failures",
	 ( number_of_failures > 0 ),
	 ( test_number > 0 ) );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Test with setvbuf and closing the source file failing
	 */
#if defined( OLECF_TEST_FUNCTION_HOOKS )

	result = olecf_test_tools_programs_run_failing(
	          &olecfinfo_main,
	          arguments,
	          &olecf_test_setvbuf_attempts_before_fail );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_tools_programs_run_failing(
	          &olecfinfo_main,
	          arguments,
	          &olecf_test_close_attempts_before_fail );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

	result = olecf_test_data_write_patched_file(
	          "programs_info_test.olecf",
	          2304,
	          surrogate,
	          2 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_tools_programs_run(
	          &olecfinfo_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfinfo_info_handle",
	 olecfinfo_info_handle );

	result = olecf_test_data_write_patched_file(
	          "programs_info_test.olecf",
	          3072,
	          invalid_string,
	          76 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_tools_programs_run(
	          &olecfinfo_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfinfo_info_handle",
	 olecfinfo_info_handle );

	result = olecf_test_data_write_patched_file(
	          "programs_info_test.olecf",
	          4096,
	          invalid_string,
	          76 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_tools_programs_run(
	          &olecfinfo_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfinfo_info_handle",
	 olecfinfo_info_handle );

	(void) remove(
	        "programs_info_test.olecf" );

	return( 1 );

on_error:
	(void) remove(
	        "programs_info_test.olecf" );

	return( 0 );
}

/* Tests the main function of olecfexport
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_programs_olecfexport(
     void )
{
	uint8_t large_stream_identifier[ 4 ] = { 6, 0, 0, 0 };
	uint8_t unused_identifier[ 4 ]       = { 0xff, 0xff, 0xff, 0xff };
	uint8_t unused_identifiers[ 8 ]      = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
	FILE *file_stream                    = NULL;

	const char *arguments[ 16 ];

	int result             = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_failures = 0;
	int test_number        = 0;
#endif

	result = olecf_test_data_write_patched_file(
	          "programs_export_test.olecf",
	          1612,
	          unused_identifier,
	          4 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The default target is the name of the source file in the current directory
	 */
	arguments[ 0 ] = "olecfexport";
	arguments[ 1 ] = "./programs_export_test.olecf";
	arguments[ 2 ] = NULL;

	result = olecf_test_tools_programs_run(
	          &olecfexport_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	result = rmdir(
	          "programs_export_test.olecf.export" );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	arguments[ 0 ] = "olecfexport";
	arguments[ 1 ] = "-c";
	arguments[ 2 ] = "invalid";
	arguments[ 3 ] = "-l";
	arguments[ 4 ] = "programs_export_test.log";
	arguments[ 5 ] = "-t";
	arguments[ 6 ] = "programs_export_test";
	arguments[ 7 ] = "programs_export_test.olecf";
	arguments[ 8 ] = NULL;

	result = olecf_test_tools_programs_run(
	          &olecfexport_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	(void) rmdir(
	        "programs_export_test.export" );

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test with malloc failing, some failures are not fatal, the handle must always be freed
	 */
	number_of_failures = 0;

	for( test_number = 0;
	     test_number < 2048;
	     test_number++ )
	{
		(void) rmdir(
		        "programs_export_test.export" );

		olecf_test_malloc_attempts_before_fail = test_number;

		result = olecf_test_tools_programs_run(
		          &olecfexport_main,
		          arguments );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		if( result == EXIT_FAILURE )
		{
			number_of_failures++;
		}
		OLECF_TEST_ASSERT_IS_NULL(
		 "olecfexport_export_handle",
		 olecfexport_export_handle );
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 2048 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_failures",
	 ( number_of_failures > 0 ),
	 ( test_number > 0 ) );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	(void) rmdir(
	        "programs_export_test.export" );

	/* Test with setvbuf, closing the source file and closing the log file failing
	 */
#if defined( OLECF_TEST_FUNCTION_HOOKS )

	result = olecf_test_tools_programs_run_failing(
	          &olecfexport_main,
	          arguments,
	          &olecf_test_setvbuf_attempts_before_fail );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) rmdir(
	        "programs_export_test.export" );

	result = olecf_test_tools_programs_run_failing(
	          &olecfexport_main,
	          arguments,
	          &olecf_test_close_attempts_before_fail );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) rmdir(
	        "programs_export_test.export" );

	result = olecf_test_tools_programs_run_failing(
	          &olecfexport_main,
	          arguments,
	          &olecf_test_fclose_attempts_before_fail );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) rmdir(
	        "programs_export_test.export" );

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

	/* Test exporting a file of which the root storage only contains LargeStream, which is
	 * directory entry 6. Its previous and next directory identifier are at offset 2304 + 68
	 */
	result = olecf_test_data_write_patched_file(
	          "programs_export_test.olecf",
	          1612,
	          large_stream_identifier,
	          4 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream = file_stream_open(
	               "programs_export_test.olecf",
	               "r+b" );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	result = file_stream_seek_offset(
	          file_stream,
	          2304 + 68,
	          SEEK_SET );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "write_size",
	 (size_t) file_stream_write(
	           file_stream,
	           unused_identifiers,
	           8 ),
	 (size_t) 8 );

	file_stream_close(
	 file_stream );

	file_stream = NULL;

	result = olecf_test_tools_programs_run(
	          &olecfexport_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	file_stream = file_stream_open(
	               "programs_export_test.export/LargeStream/StreamData.bin",
	               FILE_STREAM_BINARY_OPEN_READ );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	file_stream_close(
	 file_stream );

	file_stream = NULL;

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test with malloc failing
	 */
	for( test_number = 0;
	     test_number < 2048;
	     test_number++ )
	{
		olecf_test_tools_programs_remove_exported_stream();

		olecf_test_malloc_attempts_before_fail = test_number;

		result = olecf_test_tools_programs_run(
		          &olecfexport_main,
		          arguments );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		OLECF_TEST_ASSERT_IS_NULL(
		 "olecfexport_export_handle",
		 olecfexport_export_handle );
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 2048 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	olecf_test_tools_programs_remove_exported_stream();

	(void) remove(
	        "programs_export_test.olecf" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	olecf_test_tools_programs_remove_exported_stream();

	(void) rmdir(
	        "programs_export_test.olecf.export" );

	(void) remove(
	        "programs_export_test.olecf" );

	return( 0 );
}

#if defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT ) && defined( HAVE_LIBFUSE3 )

/* Tests the main function of olecfmount with replacements of the FUSE functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_programs_olecfmount(
     void )
{
	uint8_t unused[ 1 ]    = { 0 };

	const char *arguments[ 16 ];

	int result             = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_failures = 0;
	int test_number        = 0;
#endif

	result = olecf_test_data_write_patched_file(
	          "programs_mount_test.olecf",
	          0,
	          unused,
	          0 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	arguments[ 0 ] = "olecfmount";
	arguments[ 1 ] = "-c";
	arguments[ 2 ] = "invalid";
	arguments[ 3 ] = "-X";
	arguments[ 4 ] = "allow_other";
	arguments[ 5 ] = "programs_mount_test.olecf";
	arguments[ 6 ] = "mountpoint";
	arguments[ 7 ] = NULL;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "olecf_test_fuse_number_of_mounts",
	 olecf_test_fuse_number_of_mounts,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	arguments[ 0 ] = "olecfmount";
	arguments[ 1 ] = "-v";
	arguments[ 2 ] = "programs_mount_test.olecf";
	arguments[ 3 ] = "mountpoint";
	arguments[ 4 ] = NULL;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "olecf_test_fuse_number_of_mounts",
	 olecf_test_fuse_number_of_mounts,
	 2 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	arguments[ 0 ] = "olecfmount";
	arguments[ 1 ] = "programs_mount_test.olecf";
	arguments[ 2 ] = "mountpoint";
	arguments[ 3 ] = NULL;

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test with malloc failing, some failures are not fatal, the handle must always be freed
	 */
	number_of_failures = 0;

	for( test_number = 0;
	     test_number < 2048;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = olecf_test_tools_programs_run(
		          &olecfmount_main,
		          arguments );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		if( result == EXIT_FAILURE )
		{
			number_of_failures++;
		}
		OLECF_TEST_ASSERT_IS_NULL(
		 "olecfmount_mount_handle",
		 olecfmount_mount_handle );
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 2048 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_SUCCESS );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_failures",
	 ( number_of_failures > 0 ),
	 ( test_number > 0 ) );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Test with setvbuf failing
	 */
#if defined( OLECF_TEST_FUNCTION_HOOKS )

	result = olecf_test_tools_programs_run_failing(
	          &olecfmount_main,
	          arguments,
	          &olecf_test_setvbuf_attempts_before_fail );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

	olecf_test_fuse_new_fail = 1;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	olecf_test_fuse_new_fail = 0;

	olecf_test_fuse_mount_result = -1;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	olecf_test_fuse_mount_result = 0;

	olecf_test_fuse_daemonize_result = -1;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	olecf_test_fuse_daemonize_result = 0;

	olecf_test_fuse_loop_result = -1;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	olecf_test_fuse_loop_result = 0;

	arguments[ 0 ] = "olecfmount";
	arguments[ 1 ] = "-X";
	arguments[ 2 ] = "allow_other";
	arguments[ 3 ] = "programs_mount_test.olecf";
	arguments[ 4 ] = "mountpoint";
	arguments[ 5 ] = NULL;

	olecf_test_fuse_opt_add_arg_attempts_before_fail = 0;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	olecf_test_fuse_opt_add_arg_attempts_before_fail = 1;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	olecf_test_fuse_opt_add_arg_attempts_before_fail = 2;

	result = olecf_test_tools_programs_run(
	          &olecfmount_main,
	          arguments );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 EXIT_FAILURE );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	(void) remove(
	        "programs_mount_test.olecf" );

	return( 1 );

on_error:
	(void) remove(
	        "programs_mount_test.olecf" );

	return( 0 );
}

#endif /* defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT ) && defined( HAVE_LIBFUSE3 ) */

#endif /* defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc OLECF_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] OLECF_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc OLECF_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] OLECF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	OLECF_TEST_UNREFERENCED_PARAMETER( argc )
	OLECF_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS )

	OLECF_TEST_RUN(
	 "olecfinfo_main",
	 olecf_test_tools_programs_olecfinfo );

	OLECF_TEST_RUN(
	 "olecfexport_main",
	 olecf_test_tools_programs_olecfexport );

#if defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT ) && defined( HAVE_LIBFUSE3 )

	OLECF_TEST_RUN(
	 "olecfmount_main",
	 olecf_test_tools_programs_olecfmount );

#endif /* defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS_OLECFMOUNT ) && defined( HAVE_LIBFUSE3 ) */

#endif /* defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS ) */

	return( EXIT_SUCCESS );

#if defined( HAVE_OLECF_TEST_TOOLS_PROGRAMS )

on_error:
	return( EXIT_FAILURE );

#endif
}
