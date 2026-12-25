/*
 * Library directory_tree test program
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

/* Appends a directory entry to the list, the entry with identifier 0 is the root storage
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

	if( libolecf_directory_entry_initialize(
	     &directory_entry,
	     error ) != 1 )
	{
		return( -1 );
	}
	directory_entry->type                          = LIBOLECF_ITEM_TYPE_STORAGE;
	directory_entry->directory_identifier          = directory_identifier;
	directory_entry->previous_directory_identifier = previous_directory_identifier;
	directory_entry->next_directory_identifier     = next_directory_identifier;
	directory_entry->sub_directory_identifier      = sub_directory_identifier;

	if( directory_identifier == 0 )
	{
		directory_entry->type = LIBOLECF_ITEM_TYPE_ROOT_STORAGE;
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

/* Tests the libolecf_directory_tree_create function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_directory_tree_create(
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

	/* Test with an entry that refers to an entry that is already in the tree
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
	     2,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     &error ) != 1 )
	{
		goto on_error;
	}
	if( olecf_test_directory_tree_append_entry(
	     directory_entry_list,
	     2,
	     LIBOLECF_SECTOR_IDENTIFIER_UNUSED,
	     1,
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
	 "libolecf_directory_tree_create_large",
	 olecf_test_directory_tree_create_large );

#endif /* defined( __GNUC__ ) && !defined( LIBOLECF_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

