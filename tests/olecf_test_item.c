/*
 * Library item type test program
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
#include "../libolecf/libolecf_file.h"
#include "../libolecf/libolecf_item.h"

/* Tests the libolecf_item_free function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_item_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libolecf_item_free(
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

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

/* Tests the libolecf_item_initialize function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_item_initialize(
     void )
{
	libbfio_handle_t *file_io_handle        = NULL;
	libcerror_error_t *error                = NULL;
	libolecf_file_t *file                   = NULL;
	libolecf_internal_file_t *internal_file = NULL;
	libolecf_item_t *item                   = NULL;
	uint8_t *file_data                      = NULL;
	size_t file_size                        = 0;
	int result                              = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_malloc_fail_tests         = 1;
	int number_of_memset_fail_tests         = 1;
	int test_number                         = 0;
#endif

	file_data = olecf_test_data_generate_file(
	             &file_size,
	             LIBOLECF_ENDIAN_LITTLE );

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

	internal_file = (libolecf_internal_file_t *) file;

	/* Test regular case
	 */
	result = libolecf_item_initialize(
	          &item,
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file,
	          internal_file->directory_tree_root_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "item",
	 item );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already set
	 */
	result = libolecf_item_initialize(
	          &item,
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file,
	          internal_file->directory_tree_root_node,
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
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libolecf_item_initialize(
	          NULL,
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file,
	          internal_file->directory_tree_root_node,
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

	result = libolecf_item_initialize(
	          &item,
	          NULL,
	          file_io_handle,
	          internal_file,
	          internal_file->directory_tree_root_node,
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

	result = libolecf_item_initialize(
	          &item,
	          internal_file->io_handle,
	          NULL,
	          internal_file,
	          internal_file->directory_tree_root_node,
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

	result = libolecf_item_initialize(
	          &item,
	          internal_file->io_handle,
	          file_io_handle,
	          internal_file,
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
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = libolecf_item_initialize(
		          &item,
		          internal_file->io_handle,
		          file_io_handle,
		          internal_file,
		          internal_file->directory_tree_root_node,
		          &error );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			if( item != NULL )
			{
				libolecf_item_free(
				 &item,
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
			 "item",
			 item );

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

		result = libolecf_item_initialize(
		          &item,
		          internal_file->io_handle,
		          file_io_handle,
		          internal_file,
		          internal_file->directory_tree_root_node,
		          &error );

		if( olecf_test_memset_attempts_before_fail != -1 )
		{
			olecf_test_memset_attempts_before_fail = -1;

			if( item != NULL )
			{
				libolecf_item_free(
				 &item,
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
			 "item",
			 item );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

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

/* Tests all libolecf_item getter and sub-item functions for a given byte order
 * Returns 1 if successful or 0 if not
 */
static int olecf_test_item_getters_with_byte_order(
            uint8_t byte_order )
{
	uint8_t utf8_name[ 64 ];
	uint16_t utf16_name[ 64 ];
	uint16_t utf16_substorage[ 11 ]  = { 'S', 'u', 'b', 'S', 't', 'o', 'r', 'a', 'g', 'e', 0 };
	uint16_t utf16_path[ 24 ]        = { '\\', 'S', 'u', 'b', 'S', 't', 'o', 'r', 'a', 'g', 'e', '\\', 'S', 'h', 'o', 'r', 't', 'S', 't', 'r', 'e', 'a', 'm', 0 };
	uint16_t utf16_missing[ 8 ]      = { 'M', 'i', 's', 's', 'i', 'n', 'g', 0 };
	uint16_t utf16_empty_seg[ 3 ]    = { '\\', '\\', 0 };
	uint16_t utf16_root[ 2 ]         = { '\\', 0 };

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libolecf_file_t *file            = NULL;
	libolecf_item_t *root_item       = NULL;
	libolecf_item_t *sub_item        = NULL;
	uint8_t *file_data               = NULL;
	size_t file_size                 = 0;
	size_t utf8_name_size            = 0;
	size_t utf16_name_size           = 0;
	uint64_t creation_time           = 0;
	uint64_t modification_time       = 0;
	uint32_t item_size               = 0;
	uint8_t item_type                = 0;
	int number_of_sub_items          = 0;
	int result                       = 0;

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

	result = libolecf_file_get_root_item(
	          file,
	          &root_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test get_type
	 */
	result = libolecf_item_get_type(
	          root_item,
	          &item_type,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT8(
	 "item_type",
	 item_type,
	 LIBOLECF_ITEM_TYPE_ROOT_STORAGE );

	result = libolecf_item_get_type(
	          NULL,
	          &item_type,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_type(
	          root_item,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_utf8_name_size and get_utf8_name
	 */
	result = libolecf_item_get_utf8_name_size(
	          root_item,
	          &utf8_name_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_name_size",
	 utf8_name_size,
	 (size_t) 11 );

	result = libolecf_item_get_utf8_name(
	          root_item,
	          utf8_name,
	          sizeof( utf8_name ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_utf8_name_size(
	          NULL,
	          &utf8_name_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf8_name_size(
	          root_item,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf8_name(
	          NULL,
	          utf8_name,
	          sizeof( utf8_name ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf8_name(
	          root_item,
	          NULL,
	          sizeof( utf8_name ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf8_name(
	          root_item,
	          utf8_name,
	          1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_utf16_name_size and get_utf16_name
	 */
	result = libolecf_item_get_utf16_name_size(
	          root_item,
	          &utf16_name_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_name_size",
	 utf16_name_size,
	 (size_t) 11 );

	result = libolecf_item_get_utf16_name(
	          root_item,
	          utf16_name,
	          64,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_utf16_name_size(
	          NULL,
	          &utf16_name_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name_size(
	          root_item,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name(
	          NULL,
	          utf16_name,
	          64,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name(
	          root_item,
	          NULL,
	          64,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name(
	          root_item,
	          utf16_name,
	          1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_size, get_creation_time, get_modification_time
	 */
	result = libolecf_item_get_size(
	          root_item,
	          &item_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_size(
	          NULL,
	          &item_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_size(
	          root_item,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_creation_time(
	          root_item,
	          &creation_time,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_creation_time(
	          NULL,
	          &creation_time,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_creation_time(
	          root_item,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_modification_time(
	          root_item,
	          &modification_time,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_modification_time(
	          NULL,
	          &modification_time,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_modification_time(
	          root_item,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_number_of_sub_items and get_sub_item
	 */
	result = libolecf_item_get_number_of_sub_items(
	          root_item,
	          &number_of_sub_items,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_items",
	 number_of_sub_items,
	 4 );

	result = libolecf_item_get_number_of_sub_items(
	          NULL,
	          &number_of_sub_items,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item(
	          root_item,
	          0,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_item",
	 sub_item );

	result = libolecf_item_get_sub_item(
	          root_item,
	          0,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_free(
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_sub_item(
	          NULL,
	          0,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item(
	          root_item,
	          0,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item(
	          root_item,
	          99,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_sub_item_by_utf8_name
	 */
	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          (uint8_t *) "SubStorage",
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_item",
	 sub_item );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          (uint8_t *) "SubStorage",
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_free(
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          (uint8_t *) "Missing",
	          7,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          NULL,
	          (uint8_t *) "SubStorage",
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          root_item,
	          (uint8_t *) "SubStorage",
	          10,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_sub_item_by_utf16_name
	 */
	result = libolecf_item_get_sub_item_by_utf16_name(
	          root_item,
	          utf16_substorage,
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_item",
	 sub_item );

	result = libolecf_item_get_sub_item_by_utf16_name(
	          root_item,
	          utf16_substorage,
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_free(
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_sub_item_by_utf16_name(
	          root_item,
	          utf16_missing,
	          7,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_item_get_sub_item_by_utf16_name(
	          NULL,
	          utf16_substorage,
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf16_name(
	          root_item,
	          utf16_substorage,
	          10,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_sub_item_by_utf8_path
	 */
	result = libolecf_item_get_sub_item_by_utf8_path(
	          root_item,
	          (uint8_t *) "\\SubStorage\\ShortStream",
	          23,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_item",
	 sub_item );

	result = libolecf_item_free(
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          root_item,
	          (uint8_t *) "\\",
	          1,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_free(
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          root_item,
	          (uint8_t *) "\\\\",
	          2,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          root_item,
	          (uint8_t *) "\\Missing",
	          8,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          NULL,
	          (uint8_t *) "\\SubStorage",
	          11,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          root_item,
	          (uint8_t *) "\\SubStorage",
	          11,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_sub_item_by_utf16_path
	 */
	result = libolecf_item_get_sub_item_by_utf16_path(
	          root_item,
	          utf16_path,
	          23,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_item",
	 sub_item );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          root_item,
	          utf16_path,
	          23,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_free(
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          root_item,
	          utf16_root,
	          1,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_free(
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          root_item,
	          utf16_empty_seg,
	          2,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          root_item,
	          utf16_missing,
	          7,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          NULL,
	          utf16_path,
	          23,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          root_item,
	          utf16_path,
	          23,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libolecf_item_free(
	          &root_item,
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
	if( sub_item != NULL )
	{
		libolecf_item_free(
		 &sub_item,
		 NULL );
	}
	if( root_item != NULL )
	{
		libolecf_item_free(
		 &root_item,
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

/* Tests the libolecf_item getter functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_item_getters(
     void )
{
	int result = 0;

	result = olecf_test_item_getters_with_byte_order(
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_item_getters_with_byte_order(
	          LIBOLECF_ENDIAN_BIG );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

/* Tests the libolecf_item and libolecf_stream functions on items with missing internal values
 * and with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_item_internal_values(
     void )
{
	uint8_t utf8_path[ 23 ]                    = "SubStorage\\ShortStream";
	uint16_t utf16_name[ 32 ]                  = { 'S', 'u', 'b', 'S', 't', 'o', 'r', 'a', 'g', 'e', 0 };
	uint8_t utf8_name[ 32 ];
	uint16_t utf16_path[ 23 ];

	libbfio_handle_t *file_io_handle           = NULL;
	libcdata_tree_node_t *directory_tree_node  = NULL;
	libcerror_error_t *error                   = NULL;
	libolecf_directory_entry_t *directory_entry = NULL;
	libolecf_file_t *file                      = NULL;
	libolecf_internal_item_t *internal_item    = NULL;
	libolecf_io_handle_t *io_handle            = NULL;
	libolecf_item_t *item                      = NULL;
	libolecf_item_t *sub_item                  = NULL;
	uint8_t *file_data                         = NULL;
	size_t file_size                           = 0;
	size_t string_size                         = 0;
	off64_t offset                             = 0;
	uint64_t filetime                          = 0;
	uint32_t size                              = 0;
	uint8_t type                               = 0;
	int character_index                        = 0;
	int number_of_sub_items                    = 0;
	int result                                 = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int function_index                         = 0;
	int test_number                            = 0;
#endif

	for( character_index = 0;
	     character_index < 23;
	     character_index++ )
	{
		utf16_path[ character_index ] = (uint16_t) utf8_path[ character_index ];
	}
	file_data = olecf_test_data_generate_file(
	             &file_size,
	             LIBOLECF_ENDIAN_LITTLE );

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
	 (int) result,
	 1 );

	result = libolecf_file_initialize(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = libolecf_file_open_file_io_handle(
	          file,
	          file_io_handle,
	          LIBOLECF_OPEN_READ,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = libolecf_file_get_root_item(
	          file,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	internal_item = (libolecf_internal_item_t *) item;

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test the sub item functions with malloc and memset failing
	 */
	for( function_index = 0;
	     function_index < 10;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 64;
		     test_number++ )
		{
			if( function_index < 5 )
			{
				olecf_test_malloc_attempts_before_fail = test_number;
			}
			else
			{
				olecf_test_memset_attempts_before_fail = test_number;
			}
			switch( function_index % 5 )
			{
				case 0:
					result = libolecf_item_get_sub_item(
					          item,
					          0,
					          &sub_item,
					          &error );
					break;

				case 1:
					result = libolecf_item_get_sub_item_by_utf8_name(
					          item,
					          (uint8_t *) "SubStorage",
					          10,
					          &sub_item,
					          &error );
					break;

				case 2:
					result = libolecf_item_get_sub_item_by_utf16_name(
					          item,
					          utf16_name,
					          10,
					          &sub_item,
					          &error );
					break;

				case 3:
					result = libolecf_item_get_sub_item_by_utf8_path(
					          item,
					          (uint8_t *) "SubStorage\\ShortStream",
					          22,
					          &sub_item,
					          &error );
					break;

				default:
					result = libolecf_item_get_sub_item_by_utf16_path(
					          item,
					          utf16_path,
					          22,
					          &sub_item,
					          &error );
					break;
			}
			if( ( olecf_test_malloc_attempts_before_fail != -1 )
			 || ( olecf_test_memset_attempts_before_fail != -1 ) )
			{
				olecf_test_malloc_attempts_before_fail = -1;
				olecf_test_memset_attempts_before_fail = -1;

				break;
			}
			OLECF_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			OLECF_TEST_ASSERT_IS_NULL(
			 "sub_item",
			 sub_item );

			OLECF_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		OLECF_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 64 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libolecf_item_free(
		          &sub_item,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	/* Test an unsupported size of a UTF-8 string and a string that is too small
	 */
	result = libolecf_item_get_utf8_name(
	          item,
	          utf8_name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf8_name(
	          item,
	          utf8_name,
	          2,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name(
	          item,
	          utf16_name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name(
	          item,
	          utf16_name,
	          2,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test reading a stream with an invalid current offset and sector identifier
	 */
	result = libolecf_item_get_sub_item_by_utf8_path(
	          item,
	          (uint8_t *) "SubStorage\\LargeStream",
	          22,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( (libolecf_internal_item_t *) sub_item )->current_offset = -1;

	result = (int) libolecf_stream_read_buffer(
	                  sub_item,
	                  utf8_name,
	                  16,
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

	result = (int) libolecf_stream_seek_offset(
	                sub_item,
	                0,
	                SEEK_CUR,
	                &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	( (libolecf_internal_item_t *) sub_item )->current_offset = 0;

	( (libolecf_internal_item_t *) sub_item )->directory_entry->sector_identifier = 0x1000;

	result = (int) libolecf_stream_read_buffer(
	                  sub_item,
	                  utf8_name,
	                  16,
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

	/* Test without an IO handle
	 */
	io_handle                = internal_item->io_handle;
	internal_item->io_handle = NULL;

	result = libolecf_item_get_utf8_name_size(
	          item,
	          &string_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf8_name(
	          item,
	          utf8_name,
	          32,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name_size(
	          item,
	          &string_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name(
	          item,
	          utf16_name,
	          32,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          item,
	          (uint8_t *) "SubStorage",
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf16_name(
	          item,
	          utf16_name,
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          item,
	          (uint8_t *) "SubStorage\\ShortStream",
	          22,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          item,
	          utf16_path,
	          22,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_item->io_handle = io_handle;

	/* Test without a directory entry
	 */
	directory_entry                = internal_item->directory_entry;
	internal_item->directory_entry = NULL;

	result = libolecf_item_get_type(
	          item,
	          &type,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf8_name_size(
	          item,
	          &string_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf8_name(
	          item,
	          utf8_name,
	          32,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name_size(
	          item,
	          &string_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_utf16_name(
	          item,
	          utf16_name,
	          32,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_size(
	          item,
	          &size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_creation_time(
	          item,
	          &filetime,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_modification_time(
	          item,
	          &filetime,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_stream_read_buffer(
	          item,
	          utf8_name,
	          1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_stream_seek_offset(
	          item,
	          0,
	          SEEK_SET,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_stream_get_offset(
	          item,
	          &offset,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_item->directory_entry = directory_entry;

	/* Test without a directory tree node
	 */
	directory_tree_node                = internal_item->directory_tree_node;
	internal_item->directory_tree_node = NULL;

	result = libolecf_item_get_number_of_sub_items(
	          item,
	          &number_of_sub_items,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item(
	          item,
	          0,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          item,
	          (uint8_t *) "SubStorage",
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf16_name(
	          item,
	          utf16_name,
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          item,
	          (uint8_t *) "SubStorage\\ShortStream",
	          22,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          item,
	          utf16_path,
	          22,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_item->directory_tree_node = directory_tree_node;

	/* Test a sub item that is already set
	 */
	sub_item = (libolecf_item_t *) 0x12345678UL;

	result = libolecf_item_get_sub_item(
	          item,
	          0,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_name(
	          item,
	          (uint8_t *) "SubStorage",
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf16_name(
	          item,
	          utf16_name,
	          10,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          item,
	          (uint8_t *) "SubStorage\\ShortStream",
	          22,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libolecf_item_get_sub_item_by_utf16_path(
	          item,
	          utf16_path,
	          22,
	          &sub_item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	OLECF_TEST_ASSERT_EQUAL_INTPTR(
	 "sub_item",
	 (intptr_t) sub_item,
	 (intptr_t) 0x12345678UL );

	sub_item = NULL;

	result = libolecf_item_free(
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = libolecf_file_free(
	          &file,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
	 1 );

	result = olecf_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 (int) result,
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
	/* The sub item is not freed if it refers to the value used to test an item that is already set
	 */
	if( ( sub_item != NULL )
	 && ( sub_item != (libolecf_item_t *) 0x12345678UL ) )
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

/* Tests retrieving items by path in a file with an item with an invalid name
 * Returns 1 if successful or 0 if not
 */
int olecf_test_item_invalid_name(
     void )
{
	uint8_t utf8_path[ 23 ]          = "SubStorage\\LargeStream";
	uint16_t utf16_path[ 23 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libolecf_file_t *file            = NULL;
	libolecf_item_t *item            = NULL;
	libolecf_item_t *sub_item        = NULL;
	uint8_t *file_data               = NULL;
	size_t file_size                 = 0;
	int character_index              = 0;
	int result                       = 0;

	for( character_index = 0;
	     character_index < 23;
	     character_index++ )
	{
		utf16_path[ character_index ] = (uint16_t) utf8_path[ character_index ];
	}
	file_data = olecf_test_data_generate_file(
	             &file_size,
	             LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "file_data",
	 file_data );

	/* A lone high surrogate as the first character of the name of LargeStream
	 */
	file_data[ 2304 ] = 0x00;
	file_data[ 2305 ] = 0xd8;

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
	          utf8_path,
	          22,
	          &item,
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

	result = libolecf_file_get_item_by_utf16_path(
	          file,
	          utf16_path,
	          22,
	          &item,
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

	result = libolecf_file_get_root_item(
	          file,
	          &item,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_item_get_sub_item_by_utf8_path(
	          item,
	          utf8_path,
	          22,
	          &sub_item,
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

	result = libolecf_item_get_sub_item_by_utf16_path(
	          item,
	          utf16_path,
	          22,
	          &sub_item,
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

	/* Test paths that are not valid UTF-8 and UTF-16
	 */
	utf8_path[ 0 ]  = 0xc0;
	utf8_path[ 1 ]  = 0xc0;
	utf16_path[ 0 ] = 0xdc00;
	utf16_path[ 1 ] = 0xdc00;

	result = libolecf_item_get_sub_item_by_utf8_path(
	          item,
	          utf8_path,
	          2,
	          &sub_item,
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

	result = libolecf_item_get_sub_item_by_utf16_path(
	          item,
	          utf16_path,
	          2,
	          &sub_item,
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

	utf16_path[ 0 ] = (uint16_t) 'S';

	result = libolecf_item_get_sub_item_by_utf8_name(
	          item,
	          (uint8_t *) "SubStorage",
	          10,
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

	item     = sub_item;
	sub_item = NULL;

	result = libolecf_item_get_sub_item_by_utf8_name(
	          item,
	          (uint8_t *) "LargeStream",
	          11,
	          &sub_item,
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

	result = libolecf_item_get_sub_item_by_utf16_name(
	          item,
	          &( utf16_path[ 11 ] ),
	          11,
	          &sub_item,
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
	 "sub_item",
	 sub_item );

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
	 "libolecf_item_initialize",
	 olecf_test_item_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	OLECF_TEST_RUN(
	 "libolecf_item_free",
	 olecf_test_item_free );

	OLECF_TEST_RUN(
	 "libolecf_item_getters",
	 olecf_test_item_getters );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

	OLECF_TEST_RUN(
	 "libolecf_item_internal_values",
	 olecf_test_item_internal_values );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	OLECF_TEST_RUN(
	 "libolecf_item_invalid_name",
	 olecf_test_item_invalid_name );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
