/*
 * Library io_handle type test program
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
#include <byte_stream.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "olecf_test_functions.h"
#include "olecf_test_libbfio.h"
#include "olecf_test_libcdata.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../libolecf/libolecf_allocation_table.h"
#include "../libolecf/libolecf_definitions.h"
#include "../libolecf/libolecf_directory_entry.h"
#include "../libolecf/libolecf_io_handle.h"

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

/* Tests the libolecf_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libolecf_io_handle_t *io_handle = NULL;
	int result                      = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_io_handle_free(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_io_handle_initialize(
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

	io_handle = (libolecf_io_handle_t *) 0x12345678UL;

	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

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
		/* Test libolecf_io_handle_initialize with malloc failing
		 */
		olecf_test_malloc_attempts_before_fail = test_number;

		result = libolecf_io_handle_initialize(
		          &io_handle,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libolecf_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libolecf_io_handle_initialize with memset failing
		 */
		olecf_test_memset_attempts_before_fail = test_number;

		result = libolecf_io_handle_initialize(
		          &io_handle,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libolecf_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libolecf_io_handle_free(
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

/* Tests the libolecf_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_clear(
     void )
{
	libcerror_error_t *error        = NULL;
	libolecf_io_handle_t *io_handle = NULL;
	int result                      = 0;

	/* Initialize test
	 */
	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libolecf_io_handle_clear(
	          io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_io_handle_clear(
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

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test libolecf_io_handle_clear with memset failing
	 */
	olecf_test_memset_attempts_before_fail = 0;

	result = libolecf_io_handle_clear(
	          io_handle,
	          &error );

	if( olecf_test_memset_attempts_before_fail != -1 )
	{
		olecf_test_memset_attempts_before_fail = -1;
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

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libolecf_io_handle_free(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_io_handle_read_directory_entries function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_read_directory_entries(
     size_t sector_size,
     int number_of_sectors,
     int expected_result )
{
	libbfio_handle_t *file_io_handle      = NULL;
	libcdata_list_t *directory_entry_list = NULL;
	libcerror_error_t *error              = NULL;
	libolecf_allocation_table_t *sat      = NULL;
	libolecf_io_handle_t *io_handle       = NULL;
	uint8_t *data                         = NULL;
	size_t data_size                      = 0;
	size_t sector_offset                  = 0;
	int number_of_elements                = 0;
	int result                            = 0;
	int sector_index                      = 0;

	/* Initialize test with a directory of sectors that contain 1 stream directory entry each
	 */
	data_size = (size_t) ( number_of_sectors + 1 ) * sector_size;

	data = (uint8_t *) memory_allocate(
	                    data_size );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	memory_set(
	 data,
	 0,
	 data_size );

	result = libolecf_allocation_table_initialize(
	          &sat,
	          number_of_sectors,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( sector_index = 0;
	     sector_index < number_of_sectors;
	     sector_index++ )
	{
		/* Set the name to "A" and the type to stream
		 */
		sector_offset = (size_t) ( sector_index + 1 ) * sector_size;

		data[ sector_offset ]      = 'A';
		data[ sector_offset + 64 ] = 4;
		data[ sector_offset + 66 ] = LIBOLECF_ITEM_TYPE_STREAM;

		sat->sector_identifiers[ sector_index ] = (uint32_t) sector_index + 1;
	}
	sat->sector_identifiers[ number_of_sectors - 1 ] = LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN;

	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->byte_order  = _BYTE_STREAM_ENDIAN_LITTLE;
	io_handle->sector_size = sector_size;

	result = olecf_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          data_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_list_initialize(
	          &directory_entry_list,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_entry_list,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 expected_result );

	if( expected_result != 1 )
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	else
	{
		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libcdata_list_get_number_of_elements(
		          directory_entry_list,
		          &number_of_elements,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "number_of_elements",
		 number_of_elements,
		 number_of_sectors );
	}
	/* Test error cases
	 */
	result = libolecf_io_handle_read_directory_entries(
	          NULL,
	          file_io_handle,
	          sat,
	          directory_entry_list,
	          0,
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

	/* Clean up
	 */
	result = libcdata_list_free(
	          &directory_entry_list,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_io_handle_free(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_allocation_table_free(
	          &sat,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 data );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_entry_list != NULL )
	{
		libcdata_list_free(
		 &directory_entry_list,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		olecf_test_close_file_io_handle(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( sat != NULL )
	{
		libolecf_allocation_table_free(
		 &sat,
		 NULL );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

	OLECF_TEST_RUN(
	 "libolecf_io_handle_initialize",
	 olecf_test_io_handle_initialize );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_free",
	 olecf_test_io_handle_free );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_clear",
	 olecf_test_io_handle_clear );

	/* TODO: add tests for libolecf_io_handle_read_msat */

	/* TODO: add tests for libolecf_io_handle_read_sat */

	/* TODO: add tests for libolecf_io_handle_read_ssat */

	/* More sectors than the maximum recursion depth
	 */
	OLECF_TEST_RUN_WITH_ARGS(
	 "libolecf_io_handle_read_directory_entries",
	 olecf_test_io_handle_read_directory_entries,
	 512,
	 1100,
	 1 );

	/* The maximum number of directory entries: 32768
	 */
	OLECF_TEST_RUN_WITH_ARGS(
	 "libolecf_io_handle_read_directory_entries",
	 olecf_test_io_handle_read_directory_entries,
	 512,
	 8192,
	 1 );

	OLECF_TEST_RUN_WITH_ARGS(
	 "libolecf_io_handle_read_directory_entries",
	 olecf_test_io_handle_read_directory_entries,
	 512,
	 8193,
	 -1 );

	/* The maximum number of sectors of 4096 bytes
	 */
	OLECF_TEST_RUN_WITH_ARGS(
	 "libolecf_io_handle_read_directory_entries",
	 olecf_test_io_handle_read_directory_entries,
	 4096,
	 1025,
	 1 );

	OLECF_TEST_RUN_WITH_ARGS(
	 "libolecf_io_handle_read_directory_entries",
	 olecf_test_io_handle_read_directory_entries,
	 4096,
	 1026,
	 -1 );

	/* TODO: add tests for libolecf_io_handle_read_stream */

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

