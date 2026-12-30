/*
 * Library directory_tree functions test program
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

#include "olecf_test_libcdata.h"
#include "olecf_test_libcerror.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../libolecf/libolecf_definitions.h"
#include "../libolecf/libolecf_directory_entry.h"
#include "../libolecf/libolecf_directory_tree.h"

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

/* Helper to build a directory entry with UTF-16LE name
 * Returns 1 if successful or -1 on error
 */
static int olecf_test_directory_tree_create_entry(
            libolecf_directory_entry_t **directory_entry,
            uint32_t identifier,
            const char *ascii_name,
            uint8_t type,
            uint32_t prev_id,
            uint32_t next_id,
            uint32_t sub_id,
            uint32_t sector_id,
            libcerror_error_t **error )
{
	uint8_t *name_data = NULL;
	size_t index       = 0;
	size_t length      = 0;

	if( libolecf_directory_entry_initialize(
	     directory_entry,
	     error ) != 1 )
	{
		return( -1 );
	}
	while( ascii_name[ length ] != 0 )
	{
		length++;
	}
	name_data = (uint8_t *) memory_allocate(
	                         ( length + 1 ) * 2 );

	if( name_data == NULL )
	{
		libolecf_directory_entry_free(
		 directory_entry,
		 NULL );

		return( -1 );
	}
	for( index = 0;
	     index < length;
	     index++ )
	{
		byte_stream_copy_from_uint16_little_endian(
		 &( name_data[ index * 2 ] ),
		 (uint16_t) (uint8_t) ascii_name[ index ] );
	}
	name_data[ length * 2 ]       = 0;
	name_data[ ( length * 2 ) + 1 ] = 0;

	( *directory_entry )->directory_identifier          = identifier;
	( *directory_entry )->name                          = name_data;
	( *directory_entry )->name_size                     = (uint16_t) ( ( length + 1 ) * 2 );
	( *directory_entry )->type                          = type;
	( *directory_entry )->previous_directory_identifier = prev_id;
	( *directory_entry )->next_directory_identifier     = next_id;
	( *directory_entry )->sub_directory_identifier      = sub_id;
	( *directory_entry )->sector_identifier             = sector_id;

	return( 1 );
}

/* Appends a storage directory entry to the list, the entry with identifier 0 is the root storage
 * Returns 1 if successful or -1 on error
 */
int olecf_test_directory_tree_append_entry(
     libcdata_list_t *directory_entry_list,
     uint32_t directory_identifier,
     uint32_t previous_directory_identifier,
     uint32_t next_directory_identifier,
     uint32_t sub_directory_identifier,
     libcerror_error_t **error )
{
	libolecf_directory_entry_t *directory_entry = NULL;
	uint8_t type                                = LIBOLECF_ITEM_TYPE_STORAGE;

	if( directory_identifier == 0 )
	{
		type = LIBOLECF_ITEM_TYPE_ROOT_STORAGE;
	}
	if( olecf_test_directory_tree_create_entry(
	     &directory_entry,
	     directory_identifier,
	     "Entry",
	     type,
	     previous_directory_identifier,
	     next_directory_identifier,
	     sub_directory_identifier,
	     0,
	     error ) != 1 )
	{
		return( -1 );
	}
	if( libcdata_list_append_value(
	     directory_entry_list,
	     (intptr_t *) directory_entry,
	     error ) != 1 )
	{
		libolecf_directory_entry_free(
		 &directory_entry,
		 NULL );

		return( -1 );
	}
	return( 1 );
}

/* Tests the libolecf_directory_tree_free function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_tree_free(
     void )
{
	libcdata_tree_node_t *directory_tree_root_node = NULL;
	libcdata_tree_node_t *parent_node              = NULL;
	libcdata_tree_node_t *sub_node                 = NULL;
	libcerror_error_t *error                       = NULL;
	int level                                      = 0;
	int result                                     = 0;

	/* Test with a tree of 100000 levels
	 */
	result = libcdata_tree_node_initialize(
	          &directory_tree_root_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	parent_node = directory_tree_root_node;

	for( level = 1;
	     level < 100000;
	     level++ )
	{
		if( libcdata_tree_node_initialize(
		     &sub_node,
		     &error ) != 1 )
		{
			goto on_error;
		}
		if( libcdata_tree_node_append_node(
		     parent_node,
		     sub_node,
		     &error ) != 1 )
		{
			libcdata_tree_node_free(
			 &sub_node,
			 NULL,
			 NULL );

			goto on_error;
		}
		parent_node = sub_node;
		sub_node    = NULL;
	}
	result = libolecf_directory_tree_free(
	          &directory_tree_root_node,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "directory_tree_root_node",
	 directory_tree_root_node );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test without a tree
	 */
	result = libolecf_directory_tree_free(
	          &directory_tree_root_node,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "directory_tree_root_node",
	 directory_tree_root_node );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libolecf_directory_tree_free(
	          NULL,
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
	if( directory_tree_root_node != NULL )
	{
		libolecf_directory_tree_free(
		 &directory_tree_root_node,
		 NULL,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_directory_tree_create and lookup functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_tree_create(
     void )
{
	uint16_t utf16_child[ 6 ]                                      = { 'C', 'h', 'i', 'l', 'd', 0 };
	uint16_t utf16_missing[ 8 ]                                    = { 'M', 'i', 's', 's', 'i', 'n', 'g', 0 };

	libcdata_list_t *directory_entry_list                          = NULL;
	libcdata_tree_node_t *root_node                                = NULL;
	libcdata_tree_node_t *sub_node                                 = NULL;
	libcerror_error_t *error                                       = NULL;
	libolecf_directory_entry_t *doc_summary_entry                  = NULL;
	libolecf_directory_entry_t *entry                              = NULL;
	libolecf_directory_entry_t *summary_entry                      = NULL;
	uint32_t short_sector_start                                    = 0;
	int result                                                     = 0;

	/* Build a directory entry list:
	 * 0: Root Entry (sub=1)
	 * 1: Child (prev=2, next=3, sub=4)
	 * 2: \005SummaryInformation
	 * 3: \005DocumentSummaryInformation
	 * 4: GrandChild
	 */
	result = libcdata_list_initialize(
	          &directory_entry_list,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_directory_tree_create_entry(
	          &entry,
	          0,
	          "Root Entry",
	          LIBOLECF_ITEM_TYPE_ROOT_STORAGE,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          1,
	          5,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_list_append_value(
	          directory_entry_list,
	          (intptr_t *) entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	entry = NULL;

	result = olecf_test_directory_tree_create_entry(
	          &entry,
	          1,
	          "Child",
	          LIBOLECF_ITEM_TYPE_STORAGE,
	          2,
	          3,
	          4,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_list_append_value(
	          directory_entry_list,
	          (intptr_t *) entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	entry = NULL;

	result = olecf_test_directory_tree_create_entry(
	          &entry,
	          2,
	          "\005SummaryInformation",
	          LIBOLECF_ITEM_TYPE_STREAM,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          6,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_list_append_value(
	          directory_entry_list,
	          (intptr_t *) entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	entry = NULL;

	result = olecf_test_directory_tree_create_entry(
	          &entry,
	          3,
	          "\005DocumentSummaryInformation",
	          LIBOLECF_ITEM_TYPE_STREAM,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          7,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_list_append_value(
	          directory_entry_list,
	          (intptr_t *) entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	entry = NULL;

	result = olecf_test_directory_tree_create_entry(
	          &entry,
	          4,
	          "GrandChild",
	          LIBOLECF_ITEM_TYPE_STREAM,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          8,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_list_append_value(
	          directory_entry_list,
	          (intptr_t *) entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	entry = NULL;

	/* Test regular create
	 */
	result = libolecf_directory_tree_create(
	          &root_node,
	          &short_sector_start,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "root_node",
	 root_node );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "short_sector_start",
	 short_sector_start,
	 5 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test get_sub_node_by_utf8_name regular and not found
	 */
	result = libolecf_directory_tree_get_sub_node_by_utf8_name(
	          root_node,
	          (uint8_t *) "Child",
	          5,
	          LIBOLECF_ENDIAN_LITTLE,
	          &sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_node",
	 sub_node );

	result = libolecf_directory_tree_get_sub_node_by_utf8_name(
	          root_node,
	          (uint8_t *) "Missing",
	          7,
	          LIBOLECF_ENDIAN_LITTLE,
	          &sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_node",
	 sub_node );

	/* Test get_sub_node_by_utf8_name error cases
	 */
	result = libolecf_directory_tree_get_sub_node_by_utf8_name(
	          NULL,
	          (uint8_t *) "Child",
	          5,
	          LIBOLECF_ENDIAN_LITTLE,
	          &sub_node,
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

	result = libolecf_directory_tree_get_sub_node_by_utf8_name(
	          root_node,
	          NULL,
	          5,
	          LIBOLECF_ENDIAN_LITTLE,
	          &sub_node,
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

	result = libolecf_directory_tree_get_sub_node_by_utf8_name(
	          root_node,
	          (uint8_t *) "Child",
	          5,
	          0,
	          &sub_node,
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

	result = libolecf_directory_tree_get_sub_node_by_utf8_name(
	          root_node,
	          (uint8_t *) "Child",
	          5,
	          LIBOLECF_ENDIAN_LITTLE,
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

	/* Test get_sub_node_by_utf16_name regular and not found
	 */
	result = libolecf_directory_tree_get_sub_node_by_utf16_name(
	          root_node,
	          utf16_child,
	          5,
	          LIBOLECF_ENDIAN_LITTLE,
	          &sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "sub_node",
	 sub_node );

	result = libolecf_directory_tree_get_sub_node_by_utf16_name(
	          root_node,
	          utf16_missing,
	          7,
	          LIBOLECF_ENDIAN_LITTLE,
	          &sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "sub_node",
	 sub_node );

	/* Test get_sub_node_by_utf16_name error cases
	 */
	result = libolecf_directory_tree_get_sub_node_by_utf16_name(
	          NULL,
	          utf16_child,
	          5,
	          LIBOLECF_ENDIAN_LITTLE,
	          &sub_node,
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

	result = libolecf_directory_tree_get_sub_node_by_utf16_name(
	          root_node,
	          NULL,
	          5,
	          LIBOLECF_ENDIAN_LITTLE,
	          &sub_node,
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

	result = libolecf_directory_tree_get_sub_node_by_utf16_name(
	          root_node,
	          utf16_child,
	          5,
	          0,
	          &sub_node,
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

	result = libolecf_directory_tree_get_sub_node_by_utf16_name(
	          root_node,
	          utf16_child,
	          5,
	          LIBOLECF_ENDIAN_LITTLE,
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

	/* Test create error cases
	 */
	result = libolecf_directory_tree_create(
	          NULL,
	          &short_sector_start,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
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

	/* root_node is already set
	 */
	result = libolecf_directory_tree_create(
	          &root_node,
	          &short_sector_start,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libcdata_tree_node_free(
	          &root_node,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_directory_tree_create(
	          &root_node,
	          NULL,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create(
	          &root_node,
	          &short_sector_start,
	          NULL,
	          &summary_entry,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create(
	          &root_node,
	          &short_sector_start,
	          &doc_summary_entry,
	          NULL,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create(
	          &root_node,
	          &short_sector_start,
	          &doc_summary_entry,
	          &summary_entry,
	          NULL,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create(
	          &root_node,
	          &short_sector_start,
	          &doc_summary_entry,
	          &summary_entry,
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

	result = libcdata_list_free(
	          &directory_entry_list,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test empty list (no root storage)
	 */
	result = libcdata_list_initialize(
	          &directory_entry_list,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_directory_tree_create(
	          &root_node,
	          &short_sector_start,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "root_node",
	 root_node );

	/* Test root storage with no sub directory (sub_id == UNUSED)
	 */
	result = olecf_test_directory_tree_create_entry(
	          &entry,
	          0,
	          "Root Entry",
	          LIBOLECF_ITEM_TYPE_ROOT_STORAGE,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          5,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_list_append_value(
	          directory_entry_list,
	          (intptr_t *) entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	entry = NULL;

	result = libolecf_directory_tree_create(
	          &root_node,
	          &short_sector_start,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcdata_list_free(
	          &directory_entry_list,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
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
	if( entry != NULL )
	{
		libolecf_directory_entry_free(
		 &entry,
		 NULL );
	}
	if( root_node != NULL )
	{
		libcdata_tree_node_free(
		 &root_node,
		 NULL,
		 NULL );
	}
	if( directory_entry_list != NULL )
	{
		libcdata_list_free(
		 &directory_entry_list,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the structure of the tree created by the libolecf_directory_tree_create function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_tree_create_structure(
     void )
{
	libcdata_list_t *directory_entry_list                    = NULL;
	libcdata_tree_node_t *directory_tree_root_node           = NULL;
	libcdata_tree_node_t *sub_node                           = NULL;
	libcdata_tree_node_t *sub_sub_node                       = NULL;
	libcerror_error_t *error                                 = NULL;
	libolecf_directory_entry_t *directory_entry              = NULL;
	libolecf_directory_entry_t *document_summary_information = NULL;
	libolecf_directory_entry_t *summary_information          = NULL;
	uint32_t start_sector_identifier                         = 0;
	int number_of_sub_nodes                                  = 0;
	int result                                               = 0;

	/* Test with entry 1 in the root, that refers to entry 2 as previous, 3 as next and 4 as sub,
	 * and entry 2 that refers to entry 5 as sub and to a previous entry that does not exist
	 */
	result = libcdata_list_initialize(
	          &directory_entry_list,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     0,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     1,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     1,
	     2,
	     3,
	     4,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     2,
	     99,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     5,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     3,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     4,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     5,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     &error ) != 1 )
	{
		goto on_error;
	}
	result = libolecf_directory_tree_create(
	          &directory_tree_root_node,
	          &start_sector_identifier,
	          &document_summary_information,
	          &summary_information,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_tree_root_node",
	 directory_tree_root_node );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_get_value(
	          directory_tree_root_node,
	          (intptr_t **) &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->directory_identifier",
	 directory_entry->directory_identifier,
	 (uint32_t) 0 );

	result = libcdata_tree_node_get_number_of_sub_nodes(
	          directory_tree_root_node,
	          &number_of_sub_nodes,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_nodes",
	 number_of_sub_nodes,
	 3 );

	result = libcdata_tree_node_get_sub_node_by_index(
	          directory_tree_root_node,
	          0,
	          &sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_get_value(
	          sub_node,
	          (intptr_t **) &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->directory_identifier",
	 directory_entry->directory_identifier,
	 (uint32_t) 1 );

	result = libcdata_tree_node_get_number_of_sub_nodes(
	          sub_node,
	          &number_of_sub_nodes,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_nodes",
	 number_of_sub_nodes,
	 1 );

	result = libcdata_tree_node_get_sub_node_by_index(
	          sub_node,
	          0,
	          &sub_sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_get_value(
	          sub_sub_node,
	          (intptr_t **) &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->directory_identifier",
	 directory_entry->directory_identifier,
	 (uint32_t) 4 );

	result = libcdata_tree_node_get_number_of_sub_nodes(
	          sub_sub_node,
	          &number_of_sub_nodes,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_nodes",
	 number_of_sub_nodes,
	 0 );

	result = libcdata_tree_node_get_sub_node_by_index(
	          directory_tree_root_node,
	          1,
	          &sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_get_value(
	          sub_node,
	          (intptr_t **) &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->directory_identifier",
	 directory_entry->directory_identifier,
	 (uint32_t) 2 );

	result = libcdata_tree_node_get_number_of_sub_nodes(
	          sub_node,
	          &number_of_sub_nodes,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_nodes",
	 number_of_sub_nodes,
	 1 );

	result = libcdata_tree_node_get_sub_node_by_index(
	          sub_node,
	          0,
	          &sub_sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_get_value(
	          sub_sub_node,
	          (intptr_t **) &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->directory_identifier",
	 directory_entry->directory_identifier,
	 (uint32_t) 5 );

	result = libcdata_tree_node_get_number_of_sub_nodes(
	          sub_sub_node,
	          &number_of_sub_nodes,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_nodes",
	 number_of_sub_nodes,
	 0 );

	result = libcdata_tree_node_get_sub_node_by_index(
	          directory_tree_root_node,
	          2,
	          &sub_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_get_value(
	          sub_node,
	          (intptr_t **) &directory_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "directory_entry",
	 directory_entry );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "directory_entry->directory_identifier",
	 directory_entry->directory_identifier,
	 (uint32_t) 3 );

	result = libcdata_tree_node_get_number_of_sub_nodes(
	          sub_node,
	          &number_of_sub_nodes,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_sub_nodes",
	 number_of_sub_nodes,
	 0 );

	result = libolecf_directory_tree_free(
	          &directory_tree_root_node,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "directory_tree_root_node",
	 directory_tree_root_node );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_list_free(
	          &directory_entry_list,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test with a next entry that does not exist
	 */
	result = libcdata_list_initialize(
	          &directory_entry_list,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     0,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     1,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     1,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     99,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     &error ) != 1 )
	{
		goto on_error;
	}
	result = libolecf_directory_tree_create(
	          &directory_tree_root_node,
	          &start_sector_identifier,
	          &document_summary_information,
	          &summary_information,
	          directory_entry_list,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "directory_tree_root_node",
	 directory_tree_root_node );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcdata_list_free(
	          &directory_entry_list,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	if( directory_tree_root_node != NULL )
	{
		libolecf_directory_tree_free(
		 &directory_tree_root_node,
		 NULL,
		 NULL );
	}
	if( directory_entry_list != NULL )
	{
		libcdata_list_free(
		 &directory_entry_list,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		 NULL );
	}
	return( 0 );
}

/* Tests the libolecf_directory_tree_create function with 10000 entries that each refer to the following one
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_tree_create_large(
     void )
{
	libcdata_list_t *directory_entry_list                    = NULL;
	libcdata_tree_node_t *directory_tree_root_node           = NULL;
	libcerror_error_t *error                                 = NULL;
	libolecf_directory_entry_t *document_summary_information = NULL;
	libolecf_directory_entry_t *summary_information          = NULL;
	uint32_t directory_identifier                            = 0;
	uint32_t next_identifier                                 = 0;
	uint32_t start_sector_identifier                         = 0;
	int expected_number_of_sub_nodes                         = 0;
	int number_of_sub_nodes                                  = 0;
	int result                                               = 0;
	int use_sub_entries                                      = 0;

	for( use_sub_entries = 0;
	     use_sub_entries <= 1;
	     use_sub_entries++ )
	{
		expected_number_of_sub_nodes = 10000;

		if( use_sub_entries != 0 )
		{
			expected_number_of_sub_nodes = 1;
		}
		result = libcdata_list_initialize(
		          &directory_entry_list,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( olecf_test_directory_tree_append_entry(
		     directory_entry_list,
		     0,
		     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
		     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
		     1,
		     &error ) != 1 )
		{
			goto on_error;
		}
		for( directory_identifier = 1;
		     directory_identifier <= 10000;
		     directory_identifier++ )
		{
			next_identifier = LIBOLECF_SECTOR_IDENTIFIER_UNUSED;

			if( directory_identifier < 10000 )
			{
				next_identifier = directory_identifier + 1;
			}
			if( olecf_test_directory_tree_append_entry(
			     directory_entry_list,
			     directory_identifier,
			     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
			     ( use_sub_entries == 0 ) ? next_identifier : LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
			     ( use_sub_entries != 0 ) ? next_identifier : LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
			     &error ) != 1 )
			{
				goto on_error;
			}
		}
		result = libolecf_directory_tree_create(
		          &directory_tree_root_node,
		          &start_sector_identifier,
		          &document_summary_information,
		          &summary_information,
		          directory_entry_list,
		          LIBOLECF_ENDIAN_LITTLE,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "directory_tree_root_node",
		 directory_tree_root_node );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libcdata_tree_node_get_number_of_sub_nodes(
		          directory_tree_root_node,
		          &number_of_sub_nodes,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "number_of_sub_nodes",
		 number_of_sub_nodes,
		 expected_number_of_sub_nodes );

		result = libolecf_directory_tree_free(
		          &directory_tree_root_node,
		          NULL,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "directory_tree_root_node",
		 directory_tree_root_node );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libcdata_list_free(
		          &directory_entry_list,
		          (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( directory_tree_root_node != NULL )
	{
		libolecf_directory_tree_free(
		 &directory_tree_root_node,
		 NULL,
		 NULL );
	}
	if( directory_entry_list != NULL )
	{
		libcdata_list_free(
		 &directory_entry_list,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libolecf_directory_entry_free,
		 NULL );
	}
	return( 0 );
}

/* Tests libolecf_directory_tree_create_process_entry error cases
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_tree_create_process_entry(
     void )
{
	libcdata_list_t *directory_entry_list         = NULL;
	libcdata_tree_node_t *root_node               = NULL;
	libcerror_error_t *error                      = NULL;
	libolecf_directory_entry_t *doc_summary_entry = NULL;
	libolecf_directory_entry_t *entry             = NULL;
	libolecf_directory_entry_t *root_entry        = NULL;
	libolecf_directory_entry_t *summary_entry     = NULL;
	int result                                    = 0;

	result = libcdata_list_initialize(
	          &directory_entry_list,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_initialize(
	          &root_node,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_directory_tree_create_entry(
	          &root_entry,
	          0,
	          "Root Entry",
	          LIBOLECF_ITEM_TYPE_ROOT_STORAGE,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          1,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_directory_tree_create_entry(
	          &entry,
	          1,
	          "Child",
	          LIBOLECF_ITEM_TYPE_STREAM,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	          0,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	entry->set_in_tree = 1;

	result = libcdata_list_append_value(
	          directory_entry_list,
	          (intptr_t *) entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libolecf_directory_tree_create_process_entry(
	          NULL,
	          root_entry,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          entry,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create_process_entry(
	          root_node,
	          NULL,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          entry,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create_process_entry(
	          root_node,
	          root_entry,
	          NULL,
	          &summary_entry,
	          directory_entry_list,
	          entry,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create_process_entry(
	          root_node,
	          root_entry,
	          &doc_summary_entry,
	          NULL,
	          directory_entry_list,
	          entry,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create_process_entry(
	          root_node,
	          root_entry,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          NULL,
	          LIBOLECF_ENDIAN_LITTLE,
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

	result = libolecf_directory_tree_create_process_entry(
	          root_node,
	          root_entry,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          entry,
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

	/* Test self-referencing previous_directory_identifier
	 */
	entry->previous_directory_identifier = 1;

	result = libolecf_directory_tree_create_process_entry(
	          root_node,
	          root_entry,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          entry,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	entry->previous_directory_identifier = LIBOLECF_SECTOR_IDENTIFIER_UNUSED;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test self-referencing next_directory_identifier
	 */
	entry->next_directory_identifier = 1;

	result = libolecf_directory_tree_create_process_entry(
	          root_node,
	          root_entry,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          entry,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	entry->next_directory_identifier = LIBOLECF_SECTOR_IDENTIFIER_UNUSED;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test self-referencing sub_directory_identifier
	 */
	entry->sub_directory_identifier = 1;

	result = libolecf_directory_tree_create_process_entry(
	          root_node,
	          root_entry,
	          &doc_summary_entry,
	          &summary_entry,
	          directory_entry_list,
	          entry,
	          LIBOLECF_ENDIAN_LITTLE,
	          &error );

	entry->sub_directory_identifier = LIBOLECF_SECTOR_IDENTIFIER_UNUSED;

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
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_directory_entry_free(
	          &entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libolecf_directory_entry_free(
	          &root_entry,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_free(
	          &root_node,
	          NULL,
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
	if( entry != NULL )
	{
		libolecf_directory_entry_free(
		 &entry,
		 NULL );
	}
	if( root_entry != NULL )
	{
		libolecf_directory_entry_free(
		 &root_entry,
		 NULL );
	}
	if( root_node != NULL )
	{
		libcdata_tree_node_free(
		 &root_node,
		 NULL,
		 NULL );
	}
	if( directory_entry_list != NULL )
	{
		libcdata_list_free(
		 &directory_entry_list,
		 NULL,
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
	 "libolecf_directory_tree_free",
	 olecf_test_directory_tree_free );

	OLECF_TEST_RUN(
	 "libolecf_directory_tree_create",
	 olecf_test_directory_tree_create );

	OLECF_TEST_RUN(
	 "libolecf_directory_tree_create_structure",
	 olecf_test_directory_tree_create_structure );

	OLECF_TEST_RUN(
	 "libolecf_directory_tree_create_large",
	 olecf_test_directory_tree_create_large );

	OLECF_TEST_RUN(
	 "libolecf_directory_tree_create_process_entry",
	 olecf_test_directory_tree_create_process_entry );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
