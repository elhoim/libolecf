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

#include "olecf_test_data.h"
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

/* Tests the libolecf_io_handle_read_stream function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_read_stream(
     void )
{
	uint8_t data[ 8192 ];
	uint8_t buffer[ 1024 ];

	libcerror_error_t *error                    = NULL;
	libbfio_handle_t *file_io_handle            = NULL;
	libolecf_allocation_table_t *sat            = NULL;
	libolecf_allocation_table_t *ssat           = NULL;
	libolecf_directory_entry_t *directory_entry = NULL;
	libolecf_io_handle_t *io_handle             = NULL;
	void *memset_result                         = NULL;
	off64_t data_offset                         = 0;
	off64_t offset                              = 0;
	ssize_t read_count                          = 0;
	int result                                  = 0;

	/* Create the test data: data[ i ] = i modulo 256
	 */
	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	for( data_offset = 0;
	     data_offset < (off64_t) sizeof( data );
	     data_offset++ )
	{
		data[ data_offset ] = (uint8_t) data_offset;
	}

	/* Create the IO handle, the SAT and the file IO handle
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

	io_handle->sector_size       = 512;
	io_handle->short_sector_size = 64;
	io_handle->sector_stream_minimum_data_size = 4096;
	io_handle->short_sector_stream_start_sector_identifier = 0;

	result = libolecf_allocation_table_initialize(
	          &sat,
	          8,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sat",
	 sat );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	sat->sector_identifiers[ 0 ] = 1;
	sat->sector_identifiers[ 1 ] = 2;
	sat->sector_identifiers[ 2 ] = 3;
	sat->sector_identifiers[ 3 ] = 4;
	sat->sector_identifiers[ 4 ] = 5;
	sat->sector_identifiers[ 5 ] = 6;
	sat->sector_identifiers[ 6 ] = 7;
	sat->sector_identifiers[ 7 ] = LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN;

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          data,
	          sizeof( data ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_directory_entry_initialize(
	          &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	directory_entry->sector_identifier = 0;
	directory_entry->size              = 8192;

	/* Test reading the stream data at increasing offsets, which walks
	 * and caches the sector chain
	 */
	for( data_offset = 0;
	     data_offset < 4096;
	     data_offset += 8 )
	{
		offset = data_offset;

		read_count = libolecf_io_handle_read_stream(
		              io_handle,
		              file_io_handle,
		              sat,
		              NULL,
		              directory_entry,
		              &offset,
		              buffer,
		              8,
		              &error );

		OLECF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) 8 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "buffer",
		 memory_compare( buffer, &( data[ data_offset + 512 ] ), 8 ),
		 0 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* The read_stream function updates the offset
		 */
		OLECF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 data_offset + 8 );
	}
	offset = 0;

	/* Test reading the stream data at a decreasing offset
	 */
	read_count = libolecf_io_handle_read_stream(
	              io_handle,
	              file_io_handle,
	              sat,
	              NULL,
	              directory_entry,
	              &offset,
	              buffer,
	              8,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "buffer",
	 memory_compare( buffer, &( data[ 512 ] ), 8 ),
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading multiple sectors at once
	 */
	offset = 0;

	read_count = libolecf_io_handle_read_stream(
	              io_handle,
	              file_io_handle,
	              sat,
	              NULL,
	              directory_entry,
	              &offset,
	              buffer,
	              sizeof( buffer ),
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) sizeof( buffer ) );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "buffer",
	 memory_compare( buffer, &( data[ 512 ] ), sizeof( buffer ) ),
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_io_handle_read_stream(
	          NULL,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          NULL,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          NULL,
	          &offset,
	          buffer,
	          8,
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

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          NULL,
	          buffer,
	          8,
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

	offset = -1;

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	offset = 0;

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          NULL,
	          8,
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

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          SIZE_MAX,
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

	/* Test reading at an offset beyond the number of sector identifiers
	 * in the SAT
	 */
	offset = 4096;

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	offset = 0;

	/* Test error cases for a short-sector stream
	 */
	directory_entry->size = 64;

	result = libolecf_io_handle_read_stream(
	          io_handle,
	          file_io_handle,
	          sat,
	          NULL,
	          directory_entry,
	          &offset,
	          buffer,
	          8,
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

	result = libolecf_allocation_table_initialize(
	          &ssat,
	          8,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "ssat",
	 ssat );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading the short-sector stream data
	 */
	read_count = libolecf_io_handle_read_stream(
	              io_handle,
	              file_io_handle,
	              sat,
	              ssat,
	              directory_entry,
	              &offset,
	              buffer,
	              64,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 64 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "buffer",
	 memory_compare( buffer, &( data[ 512 ] ), 64 ),
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libolecf_allocation_table_free(
	          &ssat,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "ssat",
	 ssat );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_allocation_table_free(
	          &sat,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sat",
	 sat );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_directory_entry_free(
	          &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "directory_entry",
	 directory_entry );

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

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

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
	if( ssat != NULL )
	{
		libolecf_allocation_table_free(
		 &ssat,
		 NULL );
	}
	if( sat != NULL )
	{
		libolecf_allocation_table_free(
		 &sat,
		 NULL );
	}
	if( directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_io_handle_read_msat, read_sat, read_ssat, and read_directory_entries functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_read_tables(
     void )
{
	uint8_t msat_buffer[ 2048 ];

	libbfio_handle_t *file_io_handle  = NULL;
	libcdata_list_t *directory_list   = NULL;
	libcerror_error_t *error          = NULL;
	libolecf_allocation_table_t *msat = NULL;
	libolecf_allocation_table_t *sat  = NULL;
	libolecf_allocation_table_t *ssat = NULL;
	libolecf_io_handle_t *io_handle   = NULL;
	uint8_t *file_data                = NULL;
	void *memset_result               = NULL;
	size_t file_size                  = 0;
	uint8_t byte_order                = 0;
	int byte_order_index              = 0;
	int result                        = 0;

	/* Test MSAT reading with an extra MSAT sector (both LE and BE)
	 */
	for( byte_order_index = 0;
	     byte_order_index < 2;
	     byte_order_index++ )
	{
		byte_order = ( byte_order_index == 0 ) ? LIBOLECF_ENDIAN_LITTLE : LIBOLECF_ENDIAN_BIG;

		memset_result = memory_set(
		                 msat_buffer,
		                 0xff,
		                 sizeof( msat_buffer ) );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "memset_result",
		 memset_result );

		/* Sector 0 (offset 512): MSAT sector with 1 SAT entry (sector 1) and next = END_OF_CHAIN
		 */
		if( byte_order == LIBOLECF_ENDIAN_LITTLE )
		{
			byte_stream_copy_from_uint32_little_endian(
			 &( msat_buffer[ 512 ] ),
			 1 );
			byte_stream_copy_from_uint32_little_endian(
			 &( msat_buffer[ 512 + ( 127 * 4 ) ] ),
			 LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN );
		}
		else
		{
			byte_stream_copy_from_uint32_big_endian(
			 &( msat_buffer[ 512 ] ),
			 1 );
			byte_stream_copy_from_uint32_big_endian(
			 &( msat_buffer[ 512 + ( 127 * 4 ) ] ),
			 LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN );
		}
		result = libolecf_io_handle_initialize(
		          &io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		io_handle->sector_size       = 512;
		io_handle->short_sector_size = 64;
		io_handle->byte_order        = byte_order;

		result = olecf_test_open_file_io_handle(
		          &file_io_handle,
		          msat_buffer,
		          sizeof( msat_buffer ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_allocation_table_initialize(
		          &msat,
		          109,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_read_msat(
		          io_handle,
		          file_io_handle,
		          msat,
		          0,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		/* Test read_msat with UNUSED start sector (no-op)
		 */
		result = libolecf_io_handle_read_msat(
		          io_handle,
		          file_io_handle,
		          msat,
		          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
		          0,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Test read_msat error cases
		 */
		result = libolecf_io_handle_read_msat(
		          NULL,
		          file_io_handle,
		          msat,
		          0,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_msat(
		          io_handle,
		          file_io_handle,
		          NULL,
		          0,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_allocation_table_free(
		          &msat,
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
	}
	/* Test read_sat, read_ssat, and read_directory_entries on synthetic LE & BE files + error cases
	 */
	for( byte_order_index = 0;
	     byte_order_index < 2;
	     byte_order_index++ )
	{
		byte_order = ( byte_order_index == 0 ) ? LIBOLECF_ENDIAN_LITTLE : LIBOLECF_ENDIAN_BIG;

		file_data = olecf_test_data_generate_file(
		             &file_size,
		             byte_order );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "file_data",
		 file_data );

		result = olecf_test_open_file_io_handle(
		          &file_io_handle,
		          file_data,
		          file_size,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_initialize(
		          &io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		io_handle->sector_size       = 512;
		io_handle->short_sector_size = 64;
		io_handle->byte_order        = byte_order;

		result = libolecf_allocation_table_initialize(
		          &msat,
		          109,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		msat->sector_identifiers[ 0 ] = 0;

		result = libolecf_allocation_table_initialize(
		          &sat,
		          128,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_allocation_table_initialize(
		          &ssat,
		          128,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_list_initialize(
		          &directory_list,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_read_sat(
		          io_handle,
		          file_io_handle,
		          msat,
		          sat,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_read_ssat(
		          io_handle,
		          file_io_handle,
		          sat,
		          ssat,
		          1,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_read_directory_entries(
		          io_handle,
		          file_io_handle,
		          sat,
		          directory_list,
		          2,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Error cases for read_sat, read_ssat, read_directory_entries
		 */
		result = libolecf_io_handle_read_sat(
		          NULL,
		          file_io_handle,
		          msat,
		          sat,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_sat(
		          io_handle,
		          file_io_handle,
		          NULL,
		          sat,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_sat(
		          io_handle,
		          file_io_handle,
		          msat,
		          NULL,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_ssat(
		          NULL,
		          file_io_handle,
		          sat,
		          ssat,
		          1,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_ssat(
		          io_handle,
		          file_io_handle,
		          NULL,
		          ssat,
		          1,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_ssat(
		          io_handle,
		          file_io_handle,
		          sat,
		          NULL,
		          1,
		          1,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_directory_entries(
		          NULL,
		          file_io_handle,
		          sat,
		          directory_list,
		          2,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_directory_entries(
		          io_handle,
		          file_io_handle,
		          NULL,
		          directory_list,
		          2,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libolecf_io_handle_read_directory_entries(
		          io_handle,
		          file_io_handle,
		          sat,
		          NULL,
		          2,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		libcerror_error_free(
		 &error );

		result = libcdata_list_free(
		          &directory_list,
		          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_allocation_table_free(
		          &ssat,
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

		result = libolecf_allocation_table_free(
		          &msat,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_io_handle_free(
		          &io_handle,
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

		memory_free(
		 file_data );

		file_data = NULL;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_list != NULL )
	{
		libcdata_list_free(
		 &directory_list,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		 NULL );
	}
	if( ssat != NULL )
	{
		libolecf_allocation_table_free(
		 &ssat,
		 NULL );
	}
	if( sat != NULL )
	{
		libolecf_allocation_table_free(
		 &sat,
		 NULL );
	}
	if( msat != NULL )
	{
		libolecf_allocation_table_free(
		 &msat,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( file_data != NULL )
	{
		memory_free(
		 file_data );
	}
	return( 0 );
}

/* Tests the error cases of the libolecf_io_handle_read_msat and read_directory_entries functions
 * and the handling of the sector identifiers in read_ssat
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_read_tables_errors(
     void )
{
	uint8_t data[ 1536 ];

	olecf_test_fake_io_handle_t fake_io_handle;

	libbfio_handle_t *file_io_handle  = NULL;
	libcdata_list_t *directory_list   = NULL;
	libcerror_error_t *error          = NULL;
	libolecf_allocation_table_t *msat = NULL;
	libolecf_allocation_table_t *sat  = NULL;
	libolecf_allocation_table_t *ssat = NULL;
	libolecf_io_handle_t *io_handle   = NULL;
	void *memset_result               = NULL;
	int number_of_entries             = 0;
	int result                        = 0;

	/* Sector 0 (offset 512) contains a MSAT sector of which the next MSAT sector is itself
	 * Sector 1 (offset 1024) contains a directory entry with an invalid name size
	 */
	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	byte_stream_copy_from_uint32_little_endian(
	 &( data[ 512 ] ),
	 7 );

	data[ 1024 + 64 ] = 130;
	data[ 1024 + 66 ] = LIBOLECF_ITEM_TYPE_STREAM;

	result = olecf_test_fake_file_io_handle_initialize(
	          &file_io_handle,
	          &fake_io_handle,
	          data,
	          sizeof( data ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->sector_size       = 512;
	io_handle->short_sector_size = 64;
	io_handle->byte_order        = LIBOLECF_ENDIAN_LITTLE;

	result = libolecf_allocation_table_initialize(
	          &msat,
	          108,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_allocation_table_initialize(
	          &sat,
	          1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_allocation_table_initialize(
	          &ssat,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_list_initialize(
	          &directory_list,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_msat with a MSAT that is too small
	 */
	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          0,
	          1,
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

	result = libolecf_allocation_table_resize(
	          msat,
	          109,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test read_msat without additional MSAT sectors
	 */
	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test read_msat with a missing MSAT sector identifier
	 */
	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN,
	          1,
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

	/* Test read_msat with a MSAT sector identifier but no number of MSAT sectors
	 */
	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          0,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "msat->number_of_sector_identifiers",
	 msat->number_of_sector_identifiers,
	 109 + 127 );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "msat->sector_identifiers[ 109 ]",
	 msat->sector_identifiers[ 109 ],
	 7 );

	/* Test read_msat with a cyclic chain of MSAT sectors, of which at most 257 are read
	 */
	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          0,
	          300,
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

	/* Test read_msat with a read failure
	 */
	fake_io_handle.number_of_reads_before_fail = 0;

	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          0,
	          1,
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

	fake_io_handle.number_of_reads_before_fail = -1;

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test read_msat with malloc failing, every call uses 1 more MSAT sector than the previous one
	 * so that the MSAT needs to be resized
	 */
	olecf_test_malloc_attempts_before_fail = 0;

	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          0,
	          301,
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

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test read_msat with realloc failing when the MSAT is resized
	 */
	olecf_test_realloc_attempts_before_fail = 0;

	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          0,
	          302,
	          &error );

	if( olecf_test_realloc_attempts_before_fail != -1 )
	{
		olecf_test_realloc_attempts_before_fail = -1;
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

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Test read_msat with invalid sector sizes
	 */
	io_handle->sector_size = 0;

	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          0,
	          1,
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

	result = libolecf_io_handle_read_sat(
	          io_handle,
	          file_io_handle,
	          msat,
	          sat,
	          1,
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

	result = libolecf_io_handle_read_ssat(
	          io_handle,
	          file_io_handle,
	          sat,
	          ssat,
	          0,
	          1,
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

	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_list,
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

	io_handle->sector_size = 2;

	result = libolecf_io_handle_read_msat(
	          io_handle,
	          file_io_handle,
	          msat,
	          0,
	          1,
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

	/* Test read_directory_entries with a sector size that is not a multitude of the entry size
	 */
	io_handle->sector_size = 500;

	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_list,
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

	io_handle->sector_size = 512;

	/* Test read_ssat with fewer SSAT sectors than the sector chain and with an unused sector identifier
	 */
	result = libolecf_io_handle_read_ssat(
	          io_handle,
	          file_io_handle,
	          sat,
	          ssat,
	          0,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_io_handle_read_ssat(
	          io_handle,
	          file_io_handle,
	          sat,
	          ssat,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "ssat->number_of_sector_identifiers",
	 ssat->number_of_sector_identifiers,
	 128 );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "ssat->sector_identifiers[ 0 ]",
	 ssat->sector_identifiers[ 0 ],
	 0 );

	/* Test read_directory_entries without a root directory sector
	 */
	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_list,
	          LIBOLECF_SECTOR_IDENTIFIER_END_OF_CHAIN,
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

	/* Test read_directory_entries with an invalid directory entry
	 */
	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_list,
	          1,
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

	result = libcdata_list_get_number_of_elements(
	          directory_list,
	          &number_of_entries,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 0 );

	/* Test read_directory_entries with a read failure
	 */
	fake_io_handle.number_of_reads_before_fail = 0;

	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_list,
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

	fake_io_handle.number_of_reads_before_fail = -1;

	/* Test read_directory_entries with a sector identifier that is not in the SAT
	 */
	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_list,
	          2,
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

	/* Test read_directory_entries with a sector identifier that exceeds INT_MAX
	 */
	fake_io_handle.size = (size64_t) 1 << 42;

	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_list,
	          0x80000000UL,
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

	fake_io_handle.size = (size64_t) sizeof( data );

	/* Test read_directory_entries with a cyclic chain of directory sectors
	 */
	sat->sector_identifiers[ 0 ] = 0;

	result = libolecf_io_handle_read_directory_entries(
	          io_handle,
	          file_io_handle,
	          sat,
	          directory_list,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libcdata_list_free(
	          &directory_list,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_allocation_table_free(
	          &ssat,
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

	result = libolecf_allocation_table_free(
	          &msat,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_io_handle_free(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_list != NULL )
	{
		libcdata_list_free(
		 &directory_list,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		 NULL );
	}
	if( ssat != NULL )
	{
		libolecf_allocation_table_free(
		 &ssat,
		 NULL );
	}
	if( sat != NULL )
	{
		libolecf_allocation_table_free(
		 &sat,
		 NULL );
	}
	if( msat != NULL )
	{
		libolecf_allocation_table_free(
		 &msat,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

typedef struct olecf_test_io_handle_chain olecf_test_io_handle_chain_t;

struct olecf_test_io_handle_chain
{
	/* The stream size, streams smaller than 4096 are stored in short sectors
	 */
	uint32_t stream_size;

	/* The first sector identifier of the stream
	 */
	uint32_t sector_identifier;

	/* The SAT and SSAT entry 0
	 */
	uint32_t next_sector_identifier;

	/* The first sector identifier of the short sector stream
	 */
	uint32_t short_sector_stream_sector_identifier;

	/* The size of the file
	 */
	size64_t file_size;

	/* The offset and size to read
	 */
	off64_t offset;
	size_t size;

	/* The number of reads that succeed before a read fails, -1 if none fails
	 */
	int number_of_reads_before_fail;

	/* The number of sector chain walk iterations already done
	 */
	int number_of_iterations;
};

/* Tests the error cases of the libolecf_io_handle_read_stream function on sector chains
 * Returns 1 if successful or 0 if not
 */
int olecf_test_io_handle_read_stream_sector_chains(
     void )
{
	olecf_test_io_handle_chain_t chains[ ] = {
		/* Offset beyond the end of the file */
		{ 8192, 0, 0xfffffffeUL, 0, 4096, 4096, 16, -1, 0 },
		/* Maximum number of sector chain walk iterations */
		{ 8192, 0, 0, 0, 4096, 512, 16, -1, LIBOLECF_MAXIMUM_SECTOR_CHAIN_WALK_ITERATIONS },
		/* Chain ends before the offset */
		{ 8192, 0xfffffffeUL, 0xfffffffeUL, 0, 4096, 512, 16, -1, 0 },
		/* Sector identifier beyond the end of the file while walking the chain */
		{ 8192, 8, 0xfffffffeUL, 0, 4096, 512, 16, -1, 0 },
		/* Sector identifier not in the SAT while walking the chain */
		{ 8192, 20, 0xfffffffeUL, 0, 16384, 512, 16, -1, 0 },
		/* Sector identifier that exceeds INT_MAX while walking the chain */
		{ 8192, 0x80000000UL, 0, 0, (size64_t) 1 << 42, 512, 16, -1, 0 },
		/* Cyclic chain */
		{ 8192, 0, 0, 0, 1024, 0, 1536, -1, 0 },
		/* Chain ends before the requested size */
		{ 8192, 0, 0xfffffffeUL, 0, 4096, 0, 1024, -1, 0 },
		/* Sector identifier beyond the end of the file */
		{ 8192, 8, 0xfffffffeUL, 0, 4096, 0, 16, -1, 0 },
		/* Read failure */
		{ 8192, 0, 0xfffffffeUL, 0, 4096, 0, 16, 0, 0 },
		/* Sector identifier that exceeds INT_MAX after reading */
		{ 8192, 0x80000000UL, 0, 0, (size64_t) 1 << 42, 0, 16, -1, 0 },
		/* Sector identifier not in the SAT after reading */
		{ 8192, 20, 0xfffffffeUL, 0, 16384, 0, 16, -1, 0 },
		/* Short sector stream walk exceeds the maximum number of iterations */
		{ 128, 8, 0xfffffffeUL, 0, 1024, 0, 16, -1, LIBOLECF_MAXIMUM_SECTOR_CHAIN_WALK_ITERATIONS },
		/* Short sector stream sector identifier beyond the end of the file */
		{ 128, 8, 0xfffffffeUL, 8, 1024, 0, 16, -1, 0 },
		/* Short sector stream sector identifier that exceeds INT_MAX */
		{ 128, 0x2000000UL, 0xfffffffeUL, 0x80000000UL, (size64_t) 1 << 42, 0, 16, -1, 0 },
		/* Short sector stream sector identifier not in the SAT */
		{ 128, 8, 0xfffffffeUL, 20, 16384, 0, 16, -1, 0 } };

	uint8_t buffer[ 1536 ];
	uint8_t data[ 1536 ];

	olecf_test_fake_io_handle_t fake_io_handle;

	libbfio_handle_t *file_io_handle            = NULL;
	libcerror_error_t *error                    = NULL;
	libolecf_allocation_table_t *sat            = NULL;
	libolecf_directory_entry_t *directory_entry = NULL;
	libolecf_io_handle_t *io_handle             = NULL;
	void *memset_result                         = NULL;
	off64_t offset                              = 0;
	ssize_t read_count                          = 0;
	int chain_index                             = 0;
	int number_of_chains                        = (int) ( sizeof( chains ) / sizeof( olecf_test_io_handle_chain_t ) );
	int result                                  = 0;

	memset_result = memory_set(
	                 data,
	                 0,
	                 sizeof( data ) );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	result = libolecf_io_handle_initialize(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	io_handle->sector_size                     = 512;
	io_handle->short_sector_size               = 64;
	io_handle->sector_stream_minimum_data_size = 4096;

	result = libolecf_allocation_table_initialize(
	          &sat,
	          16,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_directory_entry_initialize(
	          &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( chain_index = 0;
	     chain_index < number_of_chains;
	     chain_index++ )
	{
		directory_entry->size                      = chains[ chain_index ].stream_size;
		directory_entry->sector_identifier         = chains[ chain_index ].sector_identifier;
		directory_entry->sector_chain_walked_count = 0;

		sat->sector_identifiers[ 0 ] = chains[ chain_index ].next_sector_identifier;

		io_handle->short_sector_stream_start_sector_identifier = chains[ chain_index ].short_sector_stream_sector_identifier;
		io_handle->sector_chain_walk_iteration_count           = chains[ chain_index ].number_of_iterations;

		result = olecf_test_fake_file_io_handle_initialize(
		          &file_io_handle,
		          &fake_io_handle,
		          data,
		          sizeof( data ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fake_io_handle.size                        = chains[ chain_index ].file_size;
		fake_io_handle.number_of_reads_before_fail = chains[ chain_index ].number_of_reads_before_fail;

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		offset = chains[ chain_index ].offset;

		read_count = libolecf_io_handle_read_stream(
		              io_handle,
		              file_io_handle,
		              sat,
		              sat,
		              directory_entry,
		              &offset,
		              buffer,
		              chains[ chain_index ].size,
		              &error );

		OLECF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	result = olecf_test_fake_file_io_handle_initialize(
	          &file_io_handle,
	          &fake_io_handle,
	          data,
	          sizeof( data ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test reading a short sector that is stored in the second sector of the short sector stream
	 */
	data[ 1024 ] = 0x5a;

	directory_entry->size                      = 128;
	directory_entry->sector_identifier         = 8;
	directory_entry->sector_chain_walked_count = 0;

	sat->sector_identifiers[ 0 ] = 1;

	io_handle->short_sector_stream_start_sector_identifier = 0;
	io_handle->sector_chain_walk_iteration_count           = 0;

	offset = 0;

	read_count = libolecf_io_handle_read_stream(
	              io_handle,
	              file_io_handle,
	              sat,
	              sat,
	              directory_entry,
	              &offset,
	              buffer,
	              16,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 16 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	OLECF_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 0 ]",
	 buffer[ 0 ],
	 0x5a );

	/* Test a missing SAT for a stream that is stored in sectors
	 */
	directory_entry->size = 8192;
	offset                = 0;

	read_count = libolecf_io_handle_read_stream(
	              io_handle,
	              file_io_handle,
	              NULL,
	              sat,
	              directory_entry,
	              &offset,
	              buffer,
	              16,
	              &error );

	OLECF_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test a file IO handle of which the size cannot be retrieved or is 0
	 */
	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( chain_index = 0;
	     chain_index < 2;
	     chain_index++ )
	{
		result = olecf_test_fake_file_io_handle_initialize(
		          &file_io_handle,
		          &fake_io_handle,
		          data,
		          sizeof( data ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libbfio_handle_open(
		          file_io_handle,
		          LIBBFIO_OPEN_READ,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		fake_io_handle.fail_get_size = ( chain_index == 0 );
		fake_io_handle.size          = 0;

		read_count = libolecf_io_handle_read_stream(
		              io_handle,
		              file_io_handle,
		              sat,
		              sat,
		              directory_entry,
		              &offset,
		              buffer,
		              16,
		              &error );

		OLECF_TEST_ASSERT_EQUAL_SSIZE(
		 "read_count",
		 read_count,
		 (ssize_t) -1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		OLECF_TEST_ASSERT_EQUAL_INT64(
		 "offset",
		 offset,
		 (int64_t) 0 );
		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	/* Clean up
	 */
	result = libolecf_directory_entry_free(
	          &directory_entry,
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

	result = libolecf_io_handle_free(
	          &io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &directory_entry,
		 NULL );
	}
	if( sat != NULL )
	{
		libolecf_allocation_table_free(
		 &sat,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libolecf_io_handle_free(
		 &io_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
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

	OLECF_TEST_RUN(
	 "libolecf_io_handle_read_tables",
	 olecf_test_io_handle_read_tables );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_read_stream",
	 olecf_test_io_handle_read_stream );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_read_tables_errors",
	 olecf_test_io_handle_read_tables_errors );

	OLECF_TEST_RUN(
	 "libolecf_io_handle_read_stream_sector_chains",
	 olecf_test_io_handle_read_stream_sector_chains );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */
}

