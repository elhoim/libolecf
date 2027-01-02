/*
 * Tools export_handle type test program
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
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../olecftools/export_handle.h"
#include "../olecftools/log_handle.h"

#if defined( WINAPI ) && !defined( __CYGWIN__ )
#include <direct.h>

#define olecf_test_tools_export_handle_remove_directory( path )	_rmdir( path )
#define OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR		"\\"
#else
#define olecf_test_tools_export_handle_remove_directory( path )	rmdir( path )
#define OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR		"/"
#endif

#define OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( name ) \
	"." OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR name OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR "StreamData.bin"

/* Removes the files and directories created by exporting LargeStream twice
 */
static void olecf_test_tools_export_handle_remove_exported_item(
             void )
{
	(void) remove(
	        OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( "LargeStream" ) );

	(void) remove(
	        OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( "Item00001" ) );

	(void) olecf_test_tools_export_handle_remove_directory(
	        "LargeStream" );

	(void) olecf_test_tools_export_handle_remove_directory(
	        "Item00001" );
}

/* Tests the export_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_initialize(
     void )
{
	export_handle_t *export_handle  = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "export_handle",
	 export_handle );

	result = export_handle_free(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Error cases
	 */
	result = export_handle_initialize(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	export_handle = (export_handle_t *) 0x12345678UL;

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	export_handle = NULL;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_free(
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

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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

		result = export_handle_initialize(
		          &export_handle,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( export_handle != NULL )
			{
				export_handle_free(
				 &export_handle,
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
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests export_handle methods on a synthetic OLECF file
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_functions(
     void )
{
	export_handle_t *export_handle = NULL;
	FILE *output_stream            = NULL;
	libcerror_error_t *error       = NULL;
	libolecf_item_t *root_item     = NULL;
	log_handle_t *log_handle       = NULL;
	system_character_t *path_out   = NULL;
	size_t path_out_size           = 0;
	int result                     = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_memcpy_fail_tests = 2;
	int test_number                 = 0;
#endif

	result = olecf_test_data_write_file(
	          "export_handle_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 "export_handle_test_out.log",
	                 FILE_STREAM_OPEN_WRITE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_open(
	          log_handle,
	          _SYSTEM_STRING( "export_handle_test.log" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	export_handle->notify_stream = output_stream;

	/* Test set_ascii_codepage
	 */
	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          _SYSTEM_STRING( "invalid-cp" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_ascii_codepage(
	          export_handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test set_target_path error cases and regular case
	 */
	result = export_handle_set_target_path(
	          NULL,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_target_path(
	          export_handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir/" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Overwrite target path to exercise free-existing-target-path branch
	 */
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test set_export_path error cases
	 */
	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          (size_t) SSIZE_MAX + 1,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          (size_t) SSIZE_MAX + 1,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_OLECF_TEST_MEMORY )
	olecf_test_malloc_attempts_before_fail = 0;

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	if( olecf_test_malloc_attempts_before_fail != -1 )
	{
		olecf_test_malloc_attempts_before_fail = -1;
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
	olecf_test_memcpy_attempts_before_fail = 0;

	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	if( olecf_test_memcpy_attempts_before_fail != -1 )
	{
		olecf_test_memcpy_attempts_before_fail = -1;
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
	result = export_handle_set_target_path(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test_dir" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	olecf_test_malloc_attempts_before_fail = 0;

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	if( olecf_test_malloc_attempts_before_fail != -1 )
	{
		olecf_test_malloc_attempts_before_fail = -1;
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
	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		olecf_test_memcpy_attempts_before_fail = test_number;

		result = export_handle_set_export_path(
		          export_handle,
		          _SYSTEM_STRING( "base" ),
		          4,
		          _SYSTEM_STRING( ".ext" ),
		          4,
		          &path_out,
		          &path_out_size,
		          &error );

		if( olecf_test_memcpy_attempts_before_fail != -1 )
		{
			olecf_test_memcpy_attempts_before_fail = -1;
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
	if( path_out != NULL )
	{
		memory_free(
		 path_out );

		path_out      = NULL;
		path_out_size = 0;
	}
	olecf_test_malloc_attempts_before_fail = 0;

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	if( olecf_test_malloc_attempts_before_fail != -1 )
	{
		olecf_test_malloc_attempts_before_fail = -1;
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
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	result = export_handle_set_export_path(
	          NULL,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          NULL,
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          NULL,
	          4,
	          &path_out,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          NULL,
	          &path_out_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_set_export_path(
	          export_handle,
	          _SYSTEM_STRING( "base" ),
	          4,
	          _SYSTEM_STRING( ".ext" ),
	          4,
	          &path_out,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test create_items_export_path
	 */
	result = export_handle_create_items_export_path(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test open_input error cases and regular open
	 */
	result = export_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "export_handle_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_open_input(
	          export_handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "nonexistent_export_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "export_handle_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test export_file error cases and regular export
	 */
	result = export_handle_export_file(
	          NULL,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item(
	          NULL,
	          NULL,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_item(
	          export_handle,
	          NULL,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_sub_items(
	          NULL,
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_sub_items(
	          export_handle,
	          NULL,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Calling export_file a second time when items_export_path already exists returns -1
	 */
	result = export_handle_export_file(
	          export_handle,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Export sub items directly into the existing directory to hit Item%05d fallback
	 */
	result = libolecf_file_get_root_item(
	          export_handle->input_file,
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_export_item(
	          export_handle,
	          root_item,
	          0,
	          1,
	          NULL,
	          0,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_sub_items(
	          export_handle,
	          root_item,
	          NULL,
	          0,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_export_sub_items(
	          export_handle,
	          root_item,
	          export_handle->items_export_path,
	          export_handle->items_export_path_size - 1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_free(
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Calling create_items_export_path again now sees existing dir -> returns 0
	 */
	result = export_handle_create_items_export_path(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test signal_abort and close
	 */
	result = export_handle_signal_abort(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_signal_abort(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_close(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = export_handle_close(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_close(
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 output_stream );

	/* Clean up exported files and directories
	 */
	remove(
	 "export_handle_test_dir.export/SubStorage/ShortStream" );
	remove(
	 "export_handle_test_dir.export/SubStorage/EmptyStream" );
	remove(
	 "export_handle_test_dir.export/SubStorage/LargeStream" );
	rmdir(
	 "export_handle_test_dir.export/SubStorage" );
	remove(
	 "export_handle_test_dir.export/_005SummaryInformation" );
	remove(
	 "export_handle_test_dir.export/_005DocumentSummaryInformation" );
	remove(
	 "export_handle_test_dir.export/_001CompObj" );
	rmdir(
	 "export_handle_test_dir.export" );
	remove(
	 "export_handle_test.log" );
	remove(
	 "export_handle_test_out.log" );
	remove(
	 "export_handle_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( root_item != NULL )
	{
		libolecf_item_free(
		 &root_item,
		 NULL );
	}
	if( path_out != NULL )
	{
		memory_free(
		 path_out );
	}
	if( export_handle != NULL )
	{
		export_handle_close(
		 export_handle,
		 NULL );
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_close(
		 log_handle,
		 NULL );
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "export_handle_test.log" );
	remove(
	 "export_handle_test_out.log" );
	remove(
	 "export_handle_test.olecf" );

	return( 0 );
}

/* Removes the files and directories created by exporting a storage or a file
 * that contains the streams of the synthetic file
 */
static void olecf_test_tools_export_handle_remove_exported_storage(
             void )
{
	const char *paths[ 4 ] = {
		OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( "SubStorage" ),
		OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( "SubStorage" OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR "ShortStream" ),
		OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( "SubStorage" OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR "EmptyStream" ),
		OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( "SubStorage" OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR "LargeStream" ) };

	const char *directories[ 4 ] = {
		"SubStorage" OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR "ShortStream",
		"SubStorage" OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR "EmptyStream",
		"SubStorage" OLECF_TEST_TOOLS_EXPORT_HANDLE_SEPARATOR "LargeStream",
		"SubStorage" };

	int path_index = 0;

	for( path_index = 0;
	     path_index < 4;
	     path_index++ )
	{
		(void) remove(
		        paths[ path_index ] );
	}
	for( path_index = 0;
	     path_index < 4;
	     path_index++ )
	{
		(void) olecf_test_tools_export_handle_remove_directory(
		        directories[ path_index ] );
	}
}

/* Tests the export_handle functions with paths that cannot be created and with failing malloc
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_export_errors(
     void )
{
#if !defined( WINAPI )
	system_character_t long_path[ 8192 ];
#endif

	export_handle_t *export_handle = NULL;
	FILE *file_stream              = NULL;
	libcerror_error_t *error       = NULL;
	libolecf_item_t *item          = NULL;
	log_handle_t *log_handle       = NULL;
	size_t path_index              = 0;
	int result                     = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int null_file                  = -1;
	int stdout_copy                = -1;
	int test_number                = 0;
#endif

	result = olecf_test_data_write_file(
	          "export_errors_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "export_errors_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_get_item_by_utf8_path(
	          export_handle->input_file,
	          (uint8_t *) "SubStorage",
	          10,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if !defined( WINAPI )

	/* A path that is longer than the file system supports
	 */
	for( path_index = 0;
	     path_index < 8191;
	     path_index++ )
	{
		long_path[ path_index ] = (system_character_t) 'a';
	}
	long_path[ 8191 ] = 0;

	result = export_handle_set_target_path(
	          export_handle,
	          long_path,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The stat function of MinGW reports that a path that is too long does not exist
	 */
#if !defined( __MINGW32__ )

	result = export_handle_create_items_export_path(
	          export_handle,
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

#endif /* !defined( __MINGW32__ ) */

	result = export_handle_export_item(
	          export_handle,
	          item,
	          0,
	          1,
	          long_path,
	          8191,
	          log_handle,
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

#endif /* !defined( WINAPI ) */

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test export_handle_export_item of a storage with malloc failing, discard
	 * the messages about sub items that cannot be exported
	 */
	fflush(
	 stdout );

	stdout_copy = dup(
	               1 );

	null_file = open(
	             "/dev/null",
	             O_WRONLY );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "stdout_copy",
	 stdout_copy,
	 -1 );

	OLECF_TEST_ASSERT_NOT_EQUAL_INT(
	 "null_file",
	 null_file,
	 -1 );

	result = dup2(
	          null_file,
	          1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );
	for( test_number = 0;
	     test_number < 2048;
	     test_number++ )
	{
		olecf_test_tools_export_handle_remove_exported_storage();

		olecf_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_item(
		          export_handle,
		          item,
		          0,
		          1,
		          _SYSTEM_STRING( "." ),
		          1,
		          log_handle,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		/* A failure to export a sub item is not fatal
		 */
		if( ( result != 1 )
		 && ( result != -1 ) )
		{
			break;
		}
		libcerror_error_free(
		 &error );
	}
	fflush(
	 stdout );

	(void) dup2(
	        stdout_copy,
	        1 );

	close(
	 stdout_copy );

	stdout_copy = -1;

	close(
	 null_file );

	null_file = -1;

	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 2048 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	olecf_test_tools_export_handle_remove_exported_storage();

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Test exporting when both the directory of the item and the numbered directory are files
	 */
	olecf_test_tools_export_handle_remove_exported_storage();

	for( path_index = 0;
	     path_index < 2;
	     path_index++ )
	{
		file_stream = file_stream_open(
		               ( path_index == 0 ) ? "SubStorage" : "Item00001",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		file_stream_close(
		 file_stream );

		file_stream = NULL;
	}
	result = export_handle_export_item(
	          export_handle,
	          item,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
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

	/* The number of the directory exceeds the size of the name
	 */
	result = export_handle_export_item(
	          export_handle,
	          item,
	          1000000000,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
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

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test the fall back on the numbered directory with malloc failing
	 */
	for( test_number = 0;
	     test_number < 2048;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_item(
		          export_handle,
		          item,
		          0,
		          1,
		          _SYSTEM_STRING( "." ),
		          1,
		          log_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 2048 );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	(void) remove(
	        "SubStorage" );

	(void) remove(
	        "Item00001" );

	result = libolecf_item_free(
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) remove(
	        "export_errors_test.olecf" );

	return( 1 );

on_error:
#if defined( HAVE_OLECF_TEST_MEMORY )
	if( stdout_copy != -1 )
	{
		(void) dup2(
		        stdout_copy,
		        1 );

		close(
		 stdout_copy );
	}
	if( null_file != -1 )
	{
		close(
		 null_file );
	}
#endif
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libolecf_item_free(
		 &item,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	olecf_test_tools_export_handle_remove_exported_storage();

	(void) remove(
	        "SubStorage" );

	(void) remove(
	        "Item00001" );

	(void) remove(
	        "export_errors_test.olecf" );

	return( 0 );
}

/* Tests the export_handle_export_item function on the data of a stream, on a stream of which
 * the sector chain is cut off and with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_export_item_data(
     void )
{
	uint8_t stream_data[ 1025 ];

	export_handle_t *export_handle = NULL;
	FILE *file_stream              = NULL;
	libcerror_error_t *error       = NULL;
	libolecf_item_t *item          = NULL;
	log_handle_t *log_handle       = NULL;
	uint8_t *file_data             = NULL;
	size_t file_size               = 0;
	size_t read_size               = 0;
	size_t write_size              = 0;
	int byte_index                 = 0;
	int file_index                 = 0;
	int result                     = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int test_number                = 0;
#endif

	file_data = olecf_test_data_generate_file(
	             &file_size,
	             LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The first file has a LargeStream of which the sector chain ends after the first sector
	 */
	for( file_index = 0;
	     file_index < 2;
	     file_index++ )
	{
		/* SAT entry 8
		 */
		file_data[ 512 + ( 8 * 4 ) ]     = ( file_index == 0 ) ? 0xfe : 9;
		file_data[ 512 + ( 8 * 4 ) + 1 ] = ( file_index == 0 ) ? 0xff : 0;
		file_data[ 512 + ( 8 * 4 ) + 2 ] = ( file_index == 0 ) ? 0xff : 0;
		file_data[ 512 + ( 8 * 4 ) + 3 ] = ( file_index == 0 ) ? 0xff : 0;

		file_stream = file_stream_open(
		               "export_item_test.olecf",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		write_size = file_stream_write(
		              file_stream,
		              file_data,
		              file_size );

		file_stream_close(
		 file_stream );

		file_stream = NULL;

		OLECF_TEST_ASSERT_EQUAL_SIZE(
		 "write_size",
		 write_size,
		 file_size );

		result = export_handle_open_input(
		          export_handle,
		          _SYSTEM_STRING( "export_item_test.olecf" ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_file_get_item_by_utf8_path(
		          export_handle->input_file,
		          (uint8_t *) "SubStorage\\LargeStream",
		          22,
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		olecf_test_tools_export_handle_remove_exported_item();

		if( file_index == 0 )
		{
			result = export_handle_export_item(
			          export_handle,
			          item,
			          0,
			          1,
			          _SYSTEM_STRING( "." ),
			          1,
			          log_handle,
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

			olecf_test_tools_export_handle_remove_exported_item();

			result = libolecf_item_free(
			          &item,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = export_handle_close(
			          export_handle,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

		}
	}
#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test export_handle_export_item with malloc failing
	 */
	for( test_number = 0;
	     test_number < 2048;
	     test_number++ )
	{
		if( libolecf_stream_seek_offset(
		     item,
		     0,
		     SEEK_SET,
		     NULL ) != 0 )
		{
			goto on_error;
		}
		olecf_test_malloc_attempts_before_fail = test_number;

		result = export_handle_export_item(
		          export_handle,
		          item,
		          0,
		          1,
		          _SYSTEM_STRING( "." ),
		          1,
		          log_handle,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		olecf_test_tools_export_handle_remove_exported_item();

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
	 2048 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	olecf_test_tools_export_handle_remove_exported_item();

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Test the exported data, a second export of the same item uses a numbered directory
	 */
	if( libolecf_stream_seek_offset(
	     item,
	     0,
	     SEEK_SET,
	     NULL ) != 0 )
	{
		goto on_error;
	}
	result = export_handle_export_item(
	          export_handle,
	          item,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( libolecf_stream_seek_offset(
	     item,
	     0,
	     SEEK_SET,
	     NULL ) != 0 )
	{
		goto on_error;
	}
	result = export_handle_export_item(
	          export_handle,
	          item,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( file_index = 0;
	     file_index < 2;
	     file_index++ )
	{
		file_stream = file_stream_open(
		               ( file_index == 0 ) ? OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( "LargeStream" ) : OLECF_TEST_TOOLS_EXPORT_HANDLE_STREAM_DATA_PATH( "Item00001" ),
		               FILE_STREAM_BINARY_OPEN_READ );
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		read_size = file_stream_read(
		             file_stream,
		             stream_data,
		             1025 );

		file_stream_close(
		 file_stream );

		file_stream = NULL;

		OLECF_TEST_ASSERT_EQUAL_SIZE(
		 "read_size",
		 read_size,
		 (size_t) 1024 );

		for( byte_index = 0;
		     byte_index < 1024;
		     byte_index++ )
		{
			OLECF_TEST_ASSERT_EQUAL_UINT8(
			 "stream_data[ byte_index ]",
			 stream_data[ byte_index ],
			 (uint8_t) ( ( byte_index + 0x20 ) & 0xff ) );
		}
	}
	result = libolecf_item_free(
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 file_data );

	olecf_test_tools_export_handle_remove_exported_item();

	(void) remove(
	        "export_item_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libolecf_item_free(
		 &item,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	olecf_test_tools_export_handle_remove_exported_item();

	(void) remove(
	        "export_item_test.olecf" );

	return( 0 );
}

/* Tests the export_handle_export_item function on items with a name that cannot be used
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_export_item_invalid_name(
     void )
{
	/* The first 2 characters of the name of LargeStream, which is directory entry 6:
	 * a lone high surrogate and a name that only consists of the end-of-string character
	 */
	uint8_t names[ 2 ][ 4 ]        = { { 0x00, 0xd8, 'a', 0x00 }, { 0x00, 0x00, 0x00, 0x00 } };
	uint8_t empty_name_size[ 2 ]   = { 0x02, 0x00 };
	FILE *file_stream              = NULL;

	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	libolecf_item_t *item          = NULL;
	libolecf_item_t *sub_item      = NULL;
	libolecf_item_t *root_item     = NULL;
	log_handle_t *log_handle       = NULL;
	int name_index                 = 0;
	int result                     = 0;

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( name_index = 0;
	     name_index < 2;
	     name_index++ )
	{
		result = olecf_test_data_write_patched_file(
		          "export_invalid_name_test.olecf",
		          2304,
		          names[ name_index ],
		          4 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* An empty name has a size of 2, the name size is at offset 64 of the directory entry
		 */
		if( name_index == 1 )
		{
			file_stream = file_stream_open(
			               "export_invalid_name_test.olecf",
			               "r+b" );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "file_stream",
			 file_stream );

			result = file_stream_seek_offset(
			          file_stream,
			          2304 + 64,
			          SEEK_SET );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			OLECF_TEST_ASSERT_EQUAL_SIZE(
			 "write_size",
			 (size_t) file_stream_write(
			           file_stream,
			           empty_name_size,
			           2 ),
			 (size_t) 2 );

			file_stream_close(
			 file_stream );

			file_stream = NULL;
		}
		result = export_handle_open_input(
		          export_handle,
		          _SYSTEM_STRING( "export_invalid_name_test.olecf" ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_file_get_root_item(
		          export_handle->input_file,
		          &root_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* SubStorage is sub item 0 and LargeStream is its sub item 2
		 */
		result = libolecf_item_get_sub_item(
		          root_item,
		          0,
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_item_get_sub_item(
		          item,
		          2,
		          &sub_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_export_item(
		          export_handle,
		          sub_item,
		          0,
		          1,
		          _SYSTEM_STRING( "." ),
		          1,
		          log_handle,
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

		result = libolecf_item_free(
		          &sub_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_item_free(
		          &item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_item_free(
		          &root_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = export_handle_close(
		          export_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

	}
	result = export_handle_free(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	(void) remove(
	        "export_invalid_name_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( sub_item != NULL )
	{
		libolecf_item_free(
		 &sub_item,
		 NULL );
	}
	if( item != NULL )
	{
		libolecf_item_free(
		 &item,
		 NULL );
	}
	if( root_item != NULL )
	{
		libolecf_item_free(
		 &root_item,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	(void) remove(
	        "export_invalid_name_test.olecf" );

	return( 0 );
}

#if defined( OLECF_TEST_FUNCTION_HOOKS )

/* Tests the export_handle_close and export_handle_free functions with close failing
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_close_failing(
     void )
{
	libcerror_error_t *error = NULL;
	export_handle_t *handle   = NULL;
	int result               = 0;

	result = olecf_test_data_write_file(
	          "export_handle_close_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "export_handle_close_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing the file fails
	 */
	olecf_test_close_attempts_before_fail = 0;

	result = export_handle_close(
	          handle,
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

	result = export_handle_free(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "export_handle_close_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing the file fails when the handle is freed
	 */
	olecf_test_close_attempts_before_fail = 0;

	result = export_handle_free(
	          &handle,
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

	OLECF_TEST_ASSERT_IS_NULL(
	 "handle",
	 handle );

	(void) remove(
	        "export_handle_close_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		export_handle_free(
		 &handle,
		 NULL );
	}
	(void) remove(
	        "export_handle_close_test.olecf" );

	return( 0 );
}

/* Tests the export_handle_export_item function with write and close failing
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_export_handle_export_item_failing_write(
     void )
{
	export_handle_t *export_handle = NULL;
	libcerror_error_t *error       = NULL;
	libolecf_item_t *item          = NULL;
	log_handle_t *log_handle       = NULL;
	int result                     = 0;

	result = olecf_test_data_write_file(
	          "export_write_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_initialize(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_initialize(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_open_input(
	          export_handle,
	          _SYSTEM_STRING( "export_write_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_get_item_by_utf8_path(
	          export_handle->input_file,
	          (uint8_t *) "SubStorage\\LargeStream",
	          22,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Writing the stream data fails
	 */
	olecf_test_tools_export_handle_remove_exported_item();

	if( libolecf_stream_seek_offset(
	     item,
	     0,
	     SEEK_SET,
	     NULL ) != 0 )
	{
		goto on_error;
	}
	olecf_test_write_attempts_before_fail = 0;

	result = export_handle_export_item(
	          export_handle,
	          item,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
	          &error );

	if( olecf_test_write_attempts_before_fail != -1 )
	{
		olecf_test_write_attempts_before_fail = -1;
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

	/* Closing the stream data file fails
	 */
	olecf_test_tools_export_handle_remove_exported_item();

	if( libolecf_stream_seek_offset(
	     item,
	     0,
	     SEEK_SET,
	     NULL ) != 0 )
	{
		goto on_error;
	}
	olecf_test_close_attempts_before_fail = 0;

	result = export_handle_export_item(
	          export_handle,
	          item,
	          0,
	          1,
	          _SYSTEM_STRING( "." ),
	          1,
	          log_handle,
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

	result = libolecf_item_free(
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = export_handle_close(
	          export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = export_handle_free(
	          &export_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = log_handle_free(
	          &log_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	olecf_test_tools_export_handle_remove_exported_item();

	(void) remove(
	        "export_write_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item != NULL )
	{
		libolecf_item_free(
		 &item,
		 NULL );
	}
	if( export_handle != NULL )
	{
		export_handle_free(
		 &export_handle,
		 NULL );
	}
	if( log_handle != NULL )
	{
		log_handle_free(
		 &log_handle,
		 NULL );
	}
	olecf_test_tools_export_handle_remove_exported_item();

	(void) remove(
	        "export_write_test.olecf" );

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
	 "export_handle_initialize",
	 olecf_test_tools_export_handle_initialize );

	OLECF_TEST_RUN(
	 "export_handle_functions",
	 olecf_test_tools_export_handle_functions );

	OLECF_TEST_RUN(
	 "export_handle_export_item_data",
	 olecf_test_tools_export_handle_export_item_data );

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	OLECF_TEST_RUN(
	 "export_handle_export_item_invalid_name",
	 olecf_test_tools_export_handle_export_item_invalid_name );

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#if defined( OLECF_TEST_FUNCTION_HOOKS )

	OLECF_TEST_RUN(
	 "export_handle_close_failing",
	 olecf_test_tools_export_handle_close_failing );

	OLECF_TEST_RUN(
	 "export_handle_export_item_failing_write",
	 olecf_test_tools_export_handle_export_item_failing_write );

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

	OLECF_TEST_RUN(
	 "export_handle_export_errors",
	 olecf_test_tools_export_handle_export_errors );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
