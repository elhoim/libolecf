/*
 * Tools mount_handle type test program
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "olecf_test_data.h"
#include "olecf_test_function_hooks.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libcpath.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../olecftools/mount_handle.h"

/* Tests the mount_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	mount_handle_t *mount_handle    = NULL;
	int result                      = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "mount_handle",
	 mount_handle );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases
	 */
	result = mount_handle_initialize(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	mount_handle = (mount_handle_t *) 0x12345678UL;

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	mount_handle = NULL;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_OLECF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		olecf_test_memset_attempts_before_fail = test_number;

		result = mount_handle_initialize(
		          &mount_handle,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( mount_handle != NULL )
			{
				mount_handle_free(
				 &mount_handle,
				 NULL );
			}
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	return( 0 );
}

static const system_character_t olecf_test_tools_mount_handle_missing_path[ 9 ] = {
	LIBCPATH_SEPARATOR, 'M', 'i', 's', 's', 'i', 'n', 'g', 0 };

static const system_character_t olecf_test_tools_mount_handle_root_path[ 2 ] = {
	LIBCPATH_SEPARATOR, 0 };

static const system_character_t olecf_test_tools_mount_handle_stream_path[ 24 ] = {
	LIBCPATH_SEPARATOR, 'S', 'u', 'b', 'S', 't', 'o', 'r', 'a', 'g', 'e',
	LIBCPATH_SEPARATOR, 'S', 'h', 'o', 'r', 't', 'S', 't', 'r', 'e', 'a', 'm', 0 };

/* Tests mount_handle open, close, codepage, signal_abort, and get_file_entry_by_path
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_handle_functions(
     void )
{
	libcerror_error_t *error       = NULL;
	mount_file_entry_t *file_entry = NULL;
	mount_handle_t *mount_handle   = NULL;
	int result                     = 0;

	result = olecf_test_data_write_file(
	          "mount_handle_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_ascii_codepage
	 */
	result = mount_handle_set_ascii_codepage(
	          mount_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_set_ascii_codepage(
	          mount_handle,
	          _SYSTEM_STRING( "invalid-cp" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_set_ascii_codepage(
	          mount_handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open error cases and regular open
	 */
	result = mount_handle_open(
	          NULL,
	          _SYSTEM_STRING( "mount_handle_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "nonexistent_mount_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_file_entry_by_path: root, subdir, stream, missing, error cases
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          olecf_test_tools_mount_handle_root_path,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          olecf_test_tools_mount_handle_stream_path,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          olecf_test_tools_mount_handle_missing_path,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_get_file_entry_by_path(
	          NULL,
	          olecf_test_tools_mount_handle_root_path,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          NULL,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          olecf_test_tools_mount_handle_root_path,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test signal_abort and close
	 */
	result = mount_handle_signal_abort(
	          mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_signal_abort(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "mount_handle_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_close(
		 mount_handle,
		 NULL );
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	remove(
	 "mount_handle_test.olecf" );

	return( 0 );
}

/* Tests the mount_handle_open and mount_handle_get_file_entry_by_path functions
 * with failing memory functions and an empty path
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_handle_open_and_paths(
     void )
{
	system_character_t empty_path[ 1 ]    = { 0 };
	system_character_t storage_path[ 12 ] = { LIBCPATH_SEPARATOR, 'S', 'u', 'b', 'S', 't', 'o', 'r', 'a', 'g', 'e', 0 };
	system_character_t name[ 16 ];

	libcerror_error_t *error              = NULL;
	mount_file_entry_t *file_entry        = NULL;
	mount_handle_t *mount_handle          = NULL;
	int result                            = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int test_number                       = 0;
#endif

	result = olecf_test_data_write_file(
	          "mount_handle_paths_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test mount_handle_open with malloc failing, the failure to read the SAT or SSAT
	 * is not reported by libolecf_file_open
	 */
	for( test_number = 0;
	     test_number < 1024;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_open(
		          mount_handle,
		          _SYSTEM_STRING( "mount_handle_paths_test.olecf" ),
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		if( result == -1 )
		{
			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		else
		{
			libcerror_error_free(
			 &error );

			result = mount_handle_close(
			          mount_handle,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 1024 );

#else
	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_paths_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Test the path of a sub storage
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          storage_path,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_name(
	          file_entry,
	          name,
	          16,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = system_string_compare(
	          name,
	          _SYSTEM_STRING( "SubStorage" ),
	          11 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test mount_handle_get_file_entry_by_path with malloc failing
	 */
	for( test_number = 0;
	     test_number < 256;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = mount_handle_get_file_entry_by_path(
		          mount_handle,
		          storage_path,
		          &file_entry,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 256 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_entry",
	 file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Test an empty path
	 */
	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          empty_path,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) remove(
	        "mount_handle_paths_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	(void) remove(
	        "mount_handle_paths_test.olecf" );

	return( 0 );
}

/* Tests the mount functions on a file with an item with an invalid name
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_handle_invalid_name(
     void )
{
	/* A lone high surrogate as the first character of the name of LargeStream,
	 * which is directory entry 6 at offset 1536 + ( 6 * 128 )
	 */
	uint8_t surrogate[ 2 ] = { 0x00, 0xd8 };
	system_character_t storage_path[ 12 ] = { LIBCPATH_SEPARATOR, 'S', 'u', 'b', 'S', 't', 'o', 'r', 'a', 'g', 'e', 0 };
	system_character_t stream_path[ 24 ]  = { LIBCPATH_SEPARATOR, 'S', 'u', 'b', 'S', 't', 'o', 'r', 'a', 'g', 'e', LIBCPATH_SEPARATOR, 'L', 'a', 'r', 'g', 'e', 'S', 't', 'r', 'e', 'a', 'm', 0 };

	libcerror_error_t *error              = NULL;
	mount_file_entry_t *file_entry        = NULL;
	mount_file_entry_t *sub_file_entry    = NULL;
	mount_handle_t *mount_handle          = NULL;
	int result                            = 0;

	result = olecf_test_data_write_patched_file(
	          "mount_handle_invalid_test.olecf",
	          2304,
	          surrogate,
	          2 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_invalid_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          stream_path,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file_entry",
	 file_entry );

	result = mount_handle_get_file_entry_by_path(
	          mount_handle,
	          storage_path,
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_file_entry_get_sub_file_entry_by_index(
	          file_entry,
	          2,
	          &sub_file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_file_entry",
	 sub_file_entry );

	result = mount_file_entry_free(
	          &file_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_close(
	          mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) remove(
	        "mount_handle_invalid_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_file_entry != NULL )
	{
		mount_file_entry_free(
		 &sub_file_entry,
		 NULL );
	}
	if( file_entry != NULL )
	{
		mount_file_entry_free(
		 &file_entry,
		 NULL );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	(void) remove(
	        "mount_handle_invalid_test.olecf" );

	return( 0 );
}

#if defined( OLECF_TEST_FUNCTION_HOOKS )

/* Tests the mount_handle_close function with close failing
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_handle_close_failing(
     void )
{
	libcerror_error_t *error     = NULL;
	mount_handle_t *mount_handle = NULL;
	int result                   = 0;

	result = olecf_test_data_write_file(
	          "mount_handle_close_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          mount_handle,
	          _SYSTEM_STRING( "mount_handle_close_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing the file fails
	 */
	olecf_test_close_attempts_before_fail = 0;

	result = mount_handle_close(
	          mount_handle,
	          &error );

	if( olecf_test_close_attempts_before_fail != -1 )
	{
		olecf_test_close_attempts_before_fail = -1;
	}
	else
	{
		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );
	}
	libcerror_error_free(
	 &error );

	result = mount_handle_free(
	          &mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) remove(
	        "mount_handle_close_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( mount_handle != NULL )
	{
		mount_handle_free(
		 &mount_handle,
		 NULL );
	}
	(void) remove(
	        "mount_handle_close_test.olecf" );

	return( 0 );
}

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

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

	OLECF_TEST_RUN(
	 "mount_handle_initialize",
	 olecf_test_tools_mount_handle_initialize );

	OLECF_TEST_RUN(
	 "mount_handle_functions",
	 olecf_test_tools_mount_handle_functions );

	OLECF_TEST_RUN(
	 "mount_handle_open_and_paths",
	 olecf_test_tools_mount_handle_open_and_paths );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	OLECF_TEST_RUN(
	 "mount_handle_invalid_name",
	 olecf_test_tools_mount_handle_invalid_name );

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#if defined( OLECF_TEST_FUNCTION_HOOKS )

	OLECF_TEST_RUN(
	 "mount_handle_close_failing",
	 olecf_test_tools_mount_handle_close_failing );

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
