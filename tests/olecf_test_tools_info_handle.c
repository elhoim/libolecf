/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../olecftools/info_handle.h"

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		olecf_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
	          NULL,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests info_handle open, print, codepage, signal_abort, and close functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_info_handle_functions(
     void )
{
	FILE *output_stream      = NULL;
	info_handle_t *handle    = NULL;
	libcerror_error_t *error = NULL;
	int result               = 0;

	result = olecf_test_data_write_file(
	          "info_handle_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 "info_handle_test.log",
	                 FILE_STREAM_OPEN_WRITE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	result = info_handle_initialize(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	handle->notify_stream = output_stream;

	/* Test set_ascii_codepage
	 */
	result = info_handle_set_ascii_codepage(
	          handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_set_ascii_codepage(
	          handle,
	          _SYSTEM_STRING( "invalid-cp" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_set_ascii_codepage(
	          handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test open_input error cases and regular open
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "info_handle_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "nonexistent_info_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "info_handle_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test all fprint functions on the rich synthetic OLECF file
	 */
	result = info_handle_file_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_items_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_unallocated_blocks_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_compound_object_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_summary_information_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_document_summary_information_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test info_handle_items_fprint when root_item is already cached and on error
	 */
	result = info_handle_items_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_OLECF_TEST_MEMORY )
	olecf_test_malloc_attempts_before_fail = 0;

	result = info_handle_item_fprint(
	          handle,
	          handle->root_item,
	          0,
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
	olecf_test_malloc_attempts_before_fail = 0;

	result = info_handle_summary_information_fprint(
	          handle,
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

	/* Test fprint error cases with NULL handle
	 */
	result = info_handle_file_fprint(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_items_fprint(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_item_fprint(
	          NULL,
	          handle->root_item,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_item_fprint(
	          handle,
	          NULL,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_unallocated_blocks_fprint(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_compound_object_fprint(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_property_value_fprint(
	          NULL,
	          NULL,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_property_section_fprint(
	          NULL,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_property_set_fprint(
	          NULL,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_property_set_stream_fprint(
	          NULL,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_document_summary_information_fprint(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_summary_information_fprint(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test non-NULL handle with NULL object arguments
	 */
	result = info_handle_property_value_fprint(
	          handle,
	          NULL,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_property_section_fprint(
	          handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_property_set_fprint(
	          handle,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_property_set_stream_fprint(
	          handle,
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
	result = info_handle_signal_abort(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_signal_abort(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = info_handle_close(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test full property info file covering all PIDSI_* and PIDDSI_* IDs
	 */
	result = olecf_test_data_write_property_info_file(
	          "info_handle_props_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "info_handle_props_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_summary_information_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_document_summary_information_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test info_handle_items_fprint when root_item is already cached and on error
	 */
	result = info_handle_items_fprint(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_OLECF_TEST_MEMORY )
	olecf_test_malloc_attempts_before_fail = 0;

	result = info_handle_item_fprint(
	          handle,
	          handle->root_item,
	          0,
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
	olecf_test_malloc_attempts_before_fail = 0;

	result = info_handle_summary_information_fprint(
	          handle,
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

	result = info_handle_close(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 output_stream );

	remove(
	 "info_handle_test.log" );
	remove(
	 "info_handle_test.olecf" );
	remove(
	 "info_handle_props_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		info_handle_close(
		 handle,
		 NULL );
		info_handle_free(
		 &handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	remove(
	 "info_handle_test.log" );
	remove(
	 "info_handle_test.olecf" );
	remove(
	 "info_handle_props_test.olecf" );

	return( 0 );
}

#if defined( HAVE_OLECF_TEST_MEMORY )

/* Tests the info_handle print functions with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_info_handle_failing_memory(
     void )
{
	int (*functions[ 3 ])( info_handle_t *, libcerror_error_t ** ) = {
		&info_handle_file_fprint,
		&info_handle_items_fprint,
		&info_handle_summary_information_fprint };

	libcerror_error_t *error  = NULL;
	info_handle_t *handle     = NULL;
	FILE *output_stream       = NULL;
	int function_index        = 0;
	int result                = 0;
	int test_number           = 0;

	result = olecf_test_data_write_property_info_file(
	          "info_handle_memory_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 "info_handle_memory_test.log",
	                 FILE_STREAM_OPEN_WRITE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	/* Write to the output stream before making malloc fail, so that its buffer is allocated
	 */
	fprintf(
	 output_stream,
	 "\n" );

	result = info_handle_initialize(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	handle->notify_stream = output_stream;

	result = info_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "info_handle_memory_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The root item is retrieved by the first print of the items
	 */
	for( function_index = 0;
	     function_index < 3;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 2048;
		     test_number++ )
		{
			olecf_test_malloc_attempts_before_fail = test_number;

			result = functions[ function_index ](
			          handle,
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
		 2048 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = info_handle_close(
	          handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_stream_close(
	 output_stream );

	(void) remove(
	        "info_handle_memory_test.log" );

	(void) remove(
	        "info_handle_memory_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		info_handle_free(
		 &handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	(void) remove(
	        "info_handle_memory_test.log" );

	(void) remove(
	        "info_handle_memory_test.olecf" );

	return( 0 );
}

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

typedef struct olecf_test_tools_info_handle_invalid_file olecf_test_tools_info_handle_invalid_file_t;

struct olecf_test_tools_info_handle_invalid_file
{
	/* The offset of the data to replace
	 */
	size_t offset;

	/* The replacement data
	 */
	const uint8_t *data;

	/* The replacement data size
	 */
	size_t data_size;

	/* The function that is expected to fail
	 */
	int (*function)( info_handle_t *, libcerror_error_t ** );
};

/* Tests the info_handle print functions on files with invalid data
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_info_handle_invalid_data(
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
	uint8_t invalid_byte_order[ 2 ] = { 0x00, 0x00 };
	/* A lone high surrogate as the first character of the name of LargeStream,
	 * which is directory entry 6 at offset 1536 + ( 6 * 128 )
	 */
	uint8_t surrogate[ 2 ] = { 0x00, 0xd8 };

	olecf_test_tools_info_handle_invalid_file_t files[ 7 ] = {
		/* SummaryInformation with an invalid string */
		{ 3072, invalid_string, 76, &info_handle_summary_information_fprint },
		/* DocumentSummaryInformation with an invalid string */
		{ 4096, invalid_string, 76, &info_handle_document_summary_information_fprint },
		/* SummaryInformation with an invalid byte order */
		{ 3072, invalid_byte_order, 2, &info_handle_summary_information_fprint },
		/* DocumentSummaryInformation with an invalid byte order */
		{ 4096, invalid_byte_order, 2, &info_handle_document_summary_information_fprint },
		/* Item with an invalid name */
		{ 2304, surrogate, 2, &info_handle_items_fprint },
		/* SummaryInformation cannot be looked up next to an item with an invalid name */
		{ 1664, surrogate, 2, &info_handle_summary_information_fprint },
		/* DocumentSummaryInformation cannot be looked up next to an item with an invalid name */
		{ 1664, surrogate, 2, &info_handle_document_summary_information_fprint } };

	libcerror_error_t *error = NULL;
	info_handle_t *handle    = NULL;
	FILE *output_stream      = NULL;
	int file_index           = 0;
	int result               = 0;

	output_stream = file_stream_open(
	                 "info_handle_invalid_test.log",
	                 FILE_STREAM_OPEN_WRITE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	for( file_index = 0;
	     file_index < 7;
	     file_index++ )
	{
		result = olecf_test_data_write_patched_file(
		          "info_handle_invalid_test.olecf",
		          files[ file_index ].offset,
		          files[ file_index ].data,
		          files[ file_index ].data_size );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = info_handle_initialize(
		          &handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		handle->notify_stream = output_stream;

		result = info_handle_open_input(
		          handle,
		          _SYSTEM_STRING( "info_handle_invalid_test.olecf" ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = files[ file_index ].function(
		          handle,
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

		result = info_handle_close(
		          handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = info_handle_free(
		          &handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

	}
	file_stream_close(
	 output_stream );

	(void) remove(
	        "info_handle_invalid_test.log" );

	(void) remove(
	        "info_handle_invalid_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		info_handle_free(
		 &handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	(void) remove(
	        "info_handle_invalid_test.log" );

	(void) remove(
	        "info_handle_invalid_test.olecf" );

	return( 0 );
}

#if defined( OLECF_TEST_FUNCTION_HOOKS )

/* Tests the info_handle_close and info_handle_free functions with close failing
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_info_handle_close_failing(
     void )
{
	libcerror_error_t *error = NULL;
	info_handle_t *handle     = NULL;
	int result               = 0;

	result = olecf_test_data_write_file(
	          "info_handle_close_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "info_handle_close_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing the file fails
	 */
	olecf_test_close_attempts_before_fail = 0;

	result = info_handle_close(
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

	result = info_handle_free(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          handle,
	          _SYSTEM_STRING( "info_handle_close_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing the file fails when the handle is freed
	 */
	olecf_test_close_attempts_before_fail = 0;

	result = info_handle_free(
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
	        "info_handle_close_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		info_handle_free(
		 &handle,
		 NULL );
	}
	(void) remove(
	        "info_handle_close_test.olecf" );

	return( 0 );
}

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

#if defined( HAVE_OLECF_TEST_MEMORY )

/* Tests the summary information print functions of an info_handle without a root item
 * with malloc and memcpy failing
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_info_handle_summary_failing_memory(
     void )
{
	int (*functions[ 2 ])( info_handle_t *, libcerror_error_t ** ) = {
		&info_handle_summary_information_fprint,
		&info_handle_document_summary_information_fprint };

	libcerror_error_t *error  = NULL;
	info_handle_t *handle     = NULL;
	FILE *output_stream       = NULL;
	int function_index        = 0;
	int result                = 0;
	int test_number           = 0;

	result = olecf_test_data_write_property_info_file(
	          "info_handle_summary_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	output_stream = file_stream_open(
	                 "info_handle_summary_test.log",
	                 FILE_STREAM_OPEN_WRITE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "output_stream",
	 output_stream );

	/* Write to the output stream before making malloc fail, so that its buffer is allocated
	 */
	fprintf(
	 output_stream,
	 "\n" );

	/* Function index 0 and 1 use a failing malloc, 2 and 3 a failing memcpy
	 */
	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 2048;
		     test_number++ )
		{
			result = info_handle_initialize(
			          &handle,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			handle->notify_stream = output_stream;

			result = info_handle_open_input(
			          handle,
			          _SYSTEM_STRING( "info_handle_summary_test.olecf" ),
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			if( function_index < 2 )
			{
				olecf_test_malloc_attempts_before_fail = test_number;
			}
			else
			{
				olecf_test_memcpy_attempts_before_fail = test_number;
			}
			result = functions[ function_index % 2 ](
			          handle,
			          &error );

			if( ( olecf_test_malloc_attempts_before_fail != -1 )
			 || ( olecf_test_memcpy_attempts_before_fail != -1 ) )
			{
				olecf_test_malloc_attempts_before_fail = -1;
				olecf_test_memcpy_attempts_before_fail = -1;

				OLECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				result = info_handle_close(
				          handle,
				          &error );

				OLECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 0 );

				result = info_handle_free(
				          &handle,
				          &error );

				OLECF_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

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

			result = info_handle_close(
			          handle,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = info_handle_free(
			          &handle,
			          &error );

			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

		}
		OLECF_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 2048 );
	}
	file_stream_close(
	 output_stream );

	(void) remove(
	        "info_handle_summary_test.log" );

	(void) remove(
	        "info_handle_summary_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( handle != NULL )
	{
		info_handle_free(
		 &handle,
		 NULL );
	}
	if( output_stream != NULL )
	{
		file_stream_close(
		 output_stream );
	}
	(void) remove(
	        "info_handle_summary_test.log" );

	(void) remove(
	        "info_handle_summary_test.olecf" );

	return( 0 );
}

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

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
	 "info_handle_initialize",
	 olecf_test_tools_info_handle_initialize );

	OLECF_TEST_RUN(
	 "info_handle_free",
	 olecf_test_tools_info_handle_free );

	OLECF_TEST_RUN(
	 "info_handle_functions",
	 olecf_test_tools_info_handle_functions );

#if defined( HAVE_OLECF_TEST_MEMORY )

	OLECF_TEST_RUN(
	 "info_handle_failing_memory",
	 olecf_test_tools_info_handle_failing_memory );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	OLECF_TEST_RUN(
	 "info_handle_invalid_data",
	 olecf_test_tools_info_handle_invalid_data );

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

#if defined( OLECF_TEST_FUNCTION_HOOKS )

	OLECF_TEST_RUN(
	 "info_handle_close_failing",
	 olecf_test_tools_info_handle_close_failing );

#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

#if defined( HAVE_OLECF_TEST_MEMORY )

	OLECF_TEST_RUN(
	 "info_handle_summary_failing_memory",
	 olecf_test_tools_info_handle_summary_failing_memory );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
