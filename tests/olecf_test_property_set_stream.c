/*
 * Library property_set_stream functions test program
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
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../libolecf/libolecf_definitions.h"
#include "../libolecf/libolecf_item.h"

#if !defined( LIBOLECF_HAVE_BFIO )

LIBOLECF_EXTERN \
int libolecf_file_open_file_io_handle(
     libolecf_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libolecf_error_t **error );

#endif /* !defined( LIBOLECF_HAVE_BFIO ) */

/* Tests the libolecf_property_set_stream_get_set function for a given byte order
 * Returns 1 if successful or 0 if not
 */
static int olecf_test_property_set_stream_get_set_with_byte_order(
            uint8_t byte_order )
{
	libbfio_handle_t *file_io_handle      = NULL;
	libcerror_error_t *error              = NULL;
	libolecf_file_t *file                 = NULL;
	libolecf_item_t *empty_item           = NULL;
	libolecf_item_t *summary_item         = NULL;
	libolecf_property_set_t *property_set = NULL;
	uint8_t *file_data                    = NULL;
	size_t file_size                      = 0;
	int number_of_sections                = 0;
	int result                            = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests       = 4;
	int test_number                       = 0;
#endif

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

	result = libolecf_file_initialize(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBOLECF_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          (uint8_t *) "\\\005SummaryInformation",
	          20,
	          &summary_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "summary_item",
	 summary_item );

	/* Test regular case
	 */
	result = libolecf_property_set_stream_get_set(
	          summary_item,
	          &property_set,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "property_set",
	 property_set );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libolecf_property_set_get_number_of_sections(
	          property_set,
	          &number_of_sections,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sections",
	 number_of_sections,
	 1 );

	/* Test error cases: already set
	 */
	result = libolecf_property_set_stream_get_set(
	          summary_item,
	          &property_set,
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

	result = libolecf_property_set_free(
	          &property_set,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases: NULL arguments
	 */
	result = libolecf_property_set_stream_get_set(
	          NULL,
	          &property_set,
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

	result = libolecf_property_set_stream_get_set(
	          summary_item,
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

	/* Test reading invalid / empty stream
	 */
	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          (uint8_t *) "\\SubStorage\\EmptyStream",
	          23,
	          &empty_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_property_set_stream_get_set(
	          empty_item,
	          &property_set,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "property_set",
	 property_set );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_free(
	          &empty_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_OLECF_TEST_MEMORY )
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = libolecf_property_set_stream_get_set(
		          summary_item,
		          &property_set,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( property_set != NULL )
			{
				libolecf_property_set_free(
				 &property_set,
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
			 "property_set",
			 property_set );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	result = libolecf_item_free(
	          &summary_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_close(
	          file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_file_free(
	          &file,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( property_set != NULL )
	{
		libolecf_property_set_free(
		 &property_set,
		 NULL );
	}
	if( empty_item != NULL )
	{
		libolecf_item_free(
		 &empty_item,
		 NULL );
	}
	if( summary_item != NULL )
	{
		libolecf_item_free(
		 &summary_item,
		 NULL );
	}
	if( file != NULL )
	{
		libolecf_file_free(
		 &file,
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

/* Tests the libolecf_property_set_stream_get_set function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_property_set_stream_get_set(
     void )
{
	int result = 0;

	result = olecf_test_property_set_stream_get_set_with_byte_order(
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_property_set_stream_get_set_with_byte_order(
	          LIBOLECF_ENDIAN_BIG );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

/* A little-endian property set stream with 1 section that contains an ASCII string property
 * and a multi value ASCII string property
 */
uint8_t olecf_test_property_set_stream_data1[ 100 ] = {
	0xfe, 0xff, 0x00, 0x00, 0x05, 0x01, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x11, 0x11, 0x11, 0x11,
	0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x30, 0x00, 0x00, 0x00,
	0x34, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x00,
	0x03, 0x00, 0x00, 0x00, 0x24, 0x00, 0x00, 0x00, 0x1e, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
	0x61, 0x62, 0x63, 0x00, 0x1e, 0x10, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
	0x61, 0x62, 0x00, 0x00 };

typedef struct olecf_test_property_set_stream_patch olecf_test_property_set_stream_patch_t;

struct olecf_test_property_set_stream_patch
{
	/* The offsets of the 32-bit values to overwrite, an offset of 0 is ignored
	 */
	uint32_t offsets[ 3 ];

	/* The values
	 */
	uint32_t values[ 3 ];
};

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

/* Tests the libolecf_property_set_stream_get_set function on damaged, cut off data
 * and failing memory functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_property_set_stream_get_set_errors(
     void )
{
	olecf_test_property_set_stream_patch_t patches[ ] = {
		/* Section offset beyond the stream */
		{ { 44, 0, 0 }, { 0x00001000UL, 0x00000000UL, 0x00000000UL } },
		/* Number of properties exceeds the stream */
		{ { 52, 0, 0 }, { 0xffffffffUL, 0x00000000UL, 0x00000000UL } },
		/* Property value offset beyond the stream */
		{ { 60, 0, 0 }, { 0x00002000UL, 0x00000000UL, 0x00000000UL } },
		/* Property value type cut off */
		{ { 60, 0, 0 }, { 0x000003ceUL, 0x00000000UL, 0x00000000UL } },
		/* 32-bit value cut off */
		{ { 60, 1020, 0 }, { 0x000003ccUL, 0x00000003UL, 0x00000000UL } },
		/* String size cut off */
		{ { 60, 1020, 0 }, { 0x000003ccUL, 0x0000001eUL, 0x00000000UL } },
		/* Number of vector values cut off */
		{ { 60, 1020, 0 }, { 0x000003ccUL, 0x0000101eUL, 0x00000000UL } },
		/* Vector value size cut off */
		{ { 60, 1016, 1020 }, { 0x000003c8UL, 0x0000101eUL, 0x00000001UL } },
		/* String size exceeds the maximum */
		{ { 76, 0, 0 }, { 0x08000001UL, 0x00000000UL, 0x00000000UL } },
		/* String data cut off */
		{ { 76, 0, 0 }, { 0x000007d0UL, 0x00000000UL, 0x00000000UL } },
		/* UTF-16 string size that overflows to 0 */
		{ { 72, 76, 0 }, { 0x0000001fUL, 0x80000000UL, 0x00000000UL } },
		/* Vector value of size 0 */
		{ { 88, 0, 0 }, { 0x00000002UL, 0x00000000UL, 0x00000000UL } },
		/* Vector value size that overflows */
		{ { 92, 0, 0 }, { 0xffffffffUL, 0x00000000UL, 0x00000000UL } },
		/* Vector value size exceeds the maximum */
		{ { 92, 0, 0 }, { 0x08000001UL, 0x00000000UL, 0x00000000UL } },
		/* Vector value data cut off */
		{ { 92, 0, 0 }, { 0x000007d0UL, 0x00000000UL, 0x00000000UL } } };

	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libolecf_file_t *file                   = NULL;
	libolecf_internal_item_t *internal_item = NULL;
	libolecf_item_t *item                   = NULL;
	libolecf_property_set_t *property_set   = NULL;
	uint8_t *file_data                      = NULL;
	uint8_t *stream_data                    = NULL;
	size_t file_size                        = 0;
	uint32_t stream_size                    = 0;
	int number_of_patches                   = (int) ( sizeof( patches ) / sizeof( olecf_test_property_set_stream_patch_t ) );
	int patch_index                         = 0;
	int result                              = 0;
	int value_index                         = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int *memory_functions[ 4 ]              = {
		&olecf_test_malloc_attempts_before_fail,
		&olecf_test_memcpy_attempts_before_fail,
		&olecf_test_memset_attempts_before_fail,
		&olecf_test_realloc_attempts_before_fail };

	int function_index                      = 0;
	int test_number                         = 0;
#endif

	file_data = olecf_test_data_generate_file_with_property_set_stream(
	             &file_size,
	             olecf_test_property_set_stream_data1,
	             sizeof( olecf_test_property_set_stream_data1 ) );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	/* The stream is stored in sectors 5 and 6
	 */
	stream_data = &( file_data[ 512 + ( 5 * 512 ) ] );

	result = olecf_test_open_file_io_handle(
	          &file_io_handle,
	          file_data,
	          file_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_initialize(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBOLECF_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_get_item_by_utf8_path(
	          file,
	          (uint8_t *) "\005SummaryInformation",
	          19,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_property_set_stream_get_set(
	          item,
	          &property_set,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_property_set_free(
	          &property_set,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test damaged data
	 */
	for( patch_index = 0;
	     patch_index < number_of_patches;
	     patch_index++ )
	{
		if( memory_set(
		     stream_data,
		     0,
		     1024 ) == NULL )
		{
			goto on_error;
		}
		if( memory_copy(
		     stream_data,
		     olecf_test_property_set_stream_data1,
		     sizeof( olecf_test_property_set_stream_data1 ) ) == NULL )
		{
			goto on_error;
		}
		for( value_index = 0;
		     value_index < 3;
		     value_index++ )
		{
			if( patches[ patch_index ].offsets[ value_index ] != 0 )
			{
				byte_stream_copy_from_uint32_little_endian(
				 &( stream_data[ patches[ patch_index ].offsets[ value_index ] ] ),
				 patches[ patch_index ].values[ value_index ] );
			}
		}
		result = libolecf_property_set_stream_get_set(
		          item,
		          &property_set,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "property_set",
		 property_set );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	if( memory_set(
	     stream_data,
	     0,
	     1024 ) == NULL )
	{
		goto on_error;
	}
	if( memory_copy(
	     stream_data,
	     olecf_test_property_set_stream_data1,
	     sizeof( olecf_test_property_set_stream_data1 ) ) == NULL )
	{
		goto on_error;
	}
	/* Test a cut off stream, store all streams in sectors to be able to change the stream size
	 */
	internal_item = (libolecf_internal_item_t *) item;

	internal_item->io_handle->sector_stream_minimum_data_size = 0;

	for( stream_size = 0;
	     stream_size < (uint32_t) sizeof( olecf_test_property_set_stream_data1 );
	     stream_size++ )
	{
		internal_item->directory_entry->size = stream_size;

		result = libolecf_property_set_stream_get_set(
		          item,
		          &property_set,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "property_set",
		 property_set );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	internal_item->directory_entry->size                      = 1024;
	internal_item->io_handle->sector_stream_minimum_data_size = 512;

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test libolecf_property_set_stream_get_set with malloc, memcpy, memset and realloc failing
	 */
	for( function_index = 0;
	     function_index < 4;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 512;
		     test_number++ )
		{
			*( memory_functions[ function_index ] ) = test_number;

			result = libolecf_property_set_stream_get_set(
			          item,
			          &property_set,
			          &error );

			if( *( memory_functions[ function_index ] ) != -1 )
			{
				*( memory_functions[ function_index ] ) = -1;

				break;
			}
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "property_set",
			 property_set );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		OLECF_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 512 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_property_set_free(
		          &property_set,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libolecf_item_free(
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_file_free(
	          &file,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( property_set != NULL )
	{
		libolecf_property_set_free(
		 &property_set,
		 NULL );
	}
	if( item != NULL )
	{
		libolecf_item_free(
		 &item,
		 NULL );
	}
	if( file != NULL )
	{
		libolecf_file_free(
		 &file,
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

	OLECF_TEST_RUN(
	 "libolecf_property_set_stream_get_set",
	 olecf_test_property_set_stream_get_set );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

	OLECF_TEST_RUN(
	 "libolecf_property_set_stream_get_set_errors",
	 olecf_test_property_set_stream_get_set_errors );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
