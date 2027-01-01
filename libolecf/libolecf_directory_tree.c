/*
 * The directory tree functions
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
#include <memory.h>
#include <types.h>

#include "libolecf_definitions.h"
#include "libolecf_directory_entry.h"
#include "libolecf_directory_list.h"
#include "libolecf_directory_tree.h"
#include "libolecf_libcdata.h"
#include "libolecf_libcerror.h"
#include "libolecf_libcnotify.h"
#include "libolecf_libuna.h"

#include "olecf_directory.h"

/* Frees the directory tree
 * The nodes are freed one by one, starting with those without sub nodes, since
 * libcdata_tree_node_free uses recursion for every level of the tree
 * Uses the value_free_function to free the value
 * Returns 1 if successful or -1 on error
 */
int libolecf_directory_tree_free(
     libcdata_tree_node_t **directory_tree_root_node,
     int (*value_free_function)(
            intptr_t **value,
            libcerror_error_t **error ),
     libcerror_error_t **error )
{
	libcdata_tree_node_t *parent_node = NULL;
	libcdata_tree_node_t *sub_node    = NULL;
	libcdata_tree_node_t *tree_node   = NULL;
	static char *function             = "libolecf_directory_tree_free";
	int number_of_sub_nodes           = 0;
	int result                        = 1;

	if( directory_tree_root_node == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid directory tree root node.",
		 function );

		return( -1 );
	}
	tree_node = *directory_tree_root_node;

	while( tree_node != NULL )
	{
		if( libcdata_tree_node_get_number_of_sub_nodes(
		     tree_node,
		     &number_of_sub_nodes,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve number of sub nodes.",
			 function );

			return( -1 );
		}
		if( number_of_sub_nodes > 0 )
		{
			if( libcdata_tree_node_get_sub_node_by_index(
			     tree_node,
			     0,
			     &sub_node,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
				 "%s: unable to retrieve first sub node.",
				 function );

				return( -1 );
			}
			tree_node = sub_node;

			continue;
		}
		parent_node = NULL;

		if( tree_node != *directory_tree_root_node )
		{
			if( libcdata_tree_node_get_parent_node(
			     tree_node,
			     &parent_node,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
				 "%s: unable to retrieve parent node.",
				 function );

				return( -1 );
			}
			if( libcdata_tree_node_remove_node(
			     parent_node,
			     tree_node,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_REMOVE_FAILED,
				 "%s: unable to remove node from parent node.",
				 function );

				return( -1 );
			}
		}
		if( libcdata_tree_node_free(
		     &tree_node,
		     value_free_function,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
			 "%s: unable to free node.",
			 function );

			result = -1;
		}
		tree_node = parent_node;
	}
	*directory_tree_root_node = NULL;

	return( result );
}

/* Create the directory tree from the directory entry list
 * Returns 1 if successful, 0 if no directory entries or -1 on error
 */
int libolecf_directory_tree_create(
     libcdata_tree_node_t **directory_tree_root_node,
     uint32_t *short_sector_stream_start_sector_identifier,
     libolecf_directory_entry_t **document_summary_information_directory_entry,
     libolecf_directory_entry_t **summary_information_directory_entry,
     libcdata_list_t *directory_entry_list,
     uint8_t byte_order,
     libcerror_error_t **error )
{
	libcdata_list_element_t *list_element       = NULL;
	libolecf_directory_entry_t *directory_entry = NULL;
	static char *function                       = "libolecf_directory_tree_create";
	int element_index                           = 0;
	int number_of_elements                      = 0;

	if( directory_tree_root_node == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid directory tree root node.",
		 function );

		return( -1 );
	}
	if( *directory_tree_root_node != NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET,
		 "%s: directory tree root node already set.",
		 function );

		return( -1 );
	}
	if( short_sector_stream_start_sector_identifier == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid short sector stream start sector identifier.",
		 function );

		return( -1 );
	}
	if( libcdata_list_get_number_of_elements(
	     directory_entry_list,
	     &number_of_elements,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of elements in directory entry list.",
		 function );

		goto on_error;
	}
	if( number_of_elements == 0 )
	{
		return( 0 );
	}
	if( libcdata_list_get_first_element(
	     directory_entry_list,
	     &list_element,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve first element of directory entry list.",
		 function );

		goto on_error;
	}
	for( element_index = 0;
	     element_index < number_of_elements;
	     element_index++ )
	{
		if( libcdata_list_element_get_value(
		     list_element,
		     (intptr_t **) &directory_entry,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve value from element: %d.",
			 function,
			 element_index );

			goto on_error;
		}
		if( directory_entry == NULL )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_VALUE_MISSING,
			 "%s: missing directory entry: %d.",
			 function,
			 element_index );

			goto on_error;
		}
		if( directory_entry->type == LIBOLECF_ITEM_TYPE_ROOT_STORAGE )
		{
			break;
		}
		if( libcdata_list_element_get_next_element(
		     list_element,
		     &list_element,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve next element of element: %d.",
			 function,
			 element_index );

			goto on_error;
		}
	}
	if( list_element == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_MISSING,
		 "%s: unable to find root storage directory entry.",
		 function );

		goto on_error;
	}
	if( directory_entry == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_MISSING,
		 "%s: missing directory entry: %d.",
		 function,
		 element_index );

		goto on_error;
	}
#if defined( HAVE_VERBOSE_OUTPUT ) || defined( HAVE_DEBUG_OUTPUT )
	if( libcnotify_verbose != 0 )
	{
		if( element_index != 0 )
		{
			libcnotify_printf(
			 "%s: root storage is not first directory entry.\n",
			 function );
		}
		if( directory_entry->previous_directory_identifier != LIBOLECF_SECTOR_IDENTIFIER_UNUSED )
		{
			libcnotify_printf(
			 "%s: previous directory identifier in root storage is not unused.\n",
			 function );
		}
		if( directory_entry->next_directory_identifier != LIBOLECF_SECTOR_IDENTIFIER_UNUSED )
		{
			libcnotify_printf(
			 "%s: next directory identifier in root storage is not unused.\n",
			 function );
		}
	}
#endif /* defined( HAVE_VERBOSE_OUTPUT ) || defined( HAVE_DEBUG_OUTPUT ) */

	if( directory_entry->sub_directory_identifier == LIBOLECF_SECTOR_IDENTIFIER_UNUSED )
	{
		return( 0 );
	}
	if( libcdata_tree_node_initialize(
	     directory_tree_root_node,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to create directory root node.",
		 function );

		goto on_error;
	}
	if( libcdata_tree_node_set_value(
	     *directory_tree_root_node,
	     (intptr_t *) directory_entry,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set directory root node value.",
		 function );

		goto on_error;
	}
	*short_sector_stream_start_sector_identifier = directory_entry->sector_identifier;

	if( libolecf_directory_tree_create_process_entry(
	     *directory_tree_root_node,
	     directory_entry,
	     document_summary_information_directory_entry,
	     summary_information_directory_entry,
	     directory_entry_list,
	     directory_entry,
	     byte_order,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to process sub directory entry.",
		 function );

		goto on_error;
	}
	directory_entry->set_in_tree = 1;

	return( 1 );

on_error:
	if( *directory_tree_root_node != NULL )
	{
		/* The directory entry is managed by the list
		 */
		libolecf_directory_tree_free(
		 directory_tree_root_node,
		 NULL,
		 NULL );
	}
	return( -1 );
}

/* Process the directory entry and adds its sub, previous and next entries to the directory tree
 * Returns 1 if successful or -1 on error
 */
int libolecf_directory_tree_create_process_entry(
     libcdata_tree_node_t *directory_tree_node,
     const libolecf_directory_entry_t *root_directory_entry,
     libolecf_directory_entry_t **document_summary_information_directory_entry,
     libolecf_directory_entry_t **summary_information_directory_entry,
     libcdata_list_t *directory_entry_list,
     libolecf_directory_entry_t *directory_entry,
     uint8_t byte_order,
     libcerror_error_t **error )
{
	libolecf_directory_tree_pending_entry_t *pending_entries = NULL;
	libcdata_tree_node_t *parent_node                        = NULL;
	libcdata_tree_node_t *tree_node                          = NULL;
	static char *function                                    = "libolecf_directory_tree_create_process_entry";
	size_t maximum_number_of_pending_entries                 = 0;
	size_t number_of_pending_entries                         = 0;
	uint32_t directory_identifier                            = 0;
	int is_next                                              = 0;
	int number_of_elements                                   = 0;
	int result                                               = 0;

	if( directory_tree_node == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid directory tree node.",
		 function );

		return( -1 );
	}
	if( root_directory_entry == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid root directory entry.",
		 function );

		return( -1 );
	}
	if( document_summary_information_directory_entry == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid document summary information directory entry.",
		 function );

		return( -1 );
	}
	if( summary_information_directory_entry == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid summary information directory entry.",
		 function );

		return( -1 );
	}
	if( directory_entry == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid directory entry.",
		 function );

		return( -1 );
	}
	if( ( byte_order != LIBOLECF_ENDIAN_BIG )
	 && ( byte_order != LIBOLECF_ENDIAN_LITTLE ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_UNSUPPORTED_VALUE,
		 "%s: unsupported byte order.",
		 function );

		return( -1 );
	}
	if( libcdata_list_get_number_of_elements(
	     directory_entry_list,
	     &number_of_elements,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of elements in directory entry list.",
		 function );

		goto on_error;
	}
	/* Every directory entry is processed once, with the exception of the root which can be processed twice,
	 * and adds at most 3 pending entries
	 */
	maximum_number_of_pending_entries = ( (size_t) number_of_elements + 1 ) * 3;

	if( maximum_number_of_pending_entries > (size_t) ( MEMORY_MAXIMUM_ALLOCATION_SIZE / sizeof( libolecf_directory_tree_pending_entry_t ) ) )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
		 "%s: invalid number of pending entries value out of bounds.",
		 function );

		goto on_error;
	}
	pending_entries = (libolecf_directory_tree_pending_entry_t *) memory_allocate(
	                                                               sizeof( libolecf_directory_tree_pending_entry_t ) * maximum_number_of_pending_entries );

	if( pending_entries == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_MEMORY,
		 LIBCERROR_MEMORY_ERROR_INSUFFICIENT,
		 "%s: unable to create pending entries.",
		 function );

		goto on_error;
	}
	if( libcdata_tree_node_get_parent_node(
	     directory_tree_node,
	     &parent_node,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve parent node.",
		 function );

		goto on_error;
	}
	while( directory_entry != NULL )
	{
		if( directory_entry->name_size == 28 )
		{
			result = libuna_utf8_string_compare_with_utf16_stream(
			          (uint8_t *) "\005DocumentSummaryInformation",
			          28,
			          directory_entry->name,
			          directory_entry->name_size,
			          byte_order,
			          error );

			if( result == -1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_GENERIC,
				 "%s: unable to compare directory entry name.",
				 function );

				goto on_error;
			}
			else if( result == LIBUNA_COMPARE_EQUAL )
			{
				*document_summary_information_directory_entry = directory_entry;
			}
		}
		else if( directory_entry->name_size == 20 )
		{
			result = libuna_utf8_string_compare_with_utf16_stream(
			          (uint8_t *) "\005SummaryInformation",
			          20,
			          directory_entry->name,
			          directory_entry->name_size,
			          byte_order,
			          error );

			if( result == -1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_GENERIC,
				 "%s: unable to compare directory entry name.",
				 function );

				goto on_error;
			}
			else if( result == LIBUNA_COMPARE_EQUAL )
			{
				*summary_information_directory_entry = directory_entry;
			}
		}
		if( ( number_of_pending_entries + 3 ) > maximum_number_of_pending_entries )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_VALUE_OUT_OF_BOUNDS,
			 "%s: invalid number of pending entries value out of bounds.",
			 function );

			goto on_error;
		}
		/* The last pending entry is processed first, hence add the entries in the order: next, previous, sub
		 */
		if( directory_entry->next_directory_identifier != LIBOLECF_SECTOR_IDENTIFIER_UNUSED )
		{
			pending_entries[ number_of_pending_entries ].parent_node = parent_node;
			pending_entries[ number_of_pending_entries ].identifier  = directory_entry->next_directory_identifier;
			pending_entries[ number_of_pending_entries ].is_next     = 1;

			number_of_pending_entries++;
		}
		if( directory_entry->previous_directory_identifier != LIBOLECF_SECTOR_IDENTIFIER_UNUSED )
		{
			pending_entries[ number_of_pending_entries ].parent_node = parent_node;
			pending_entries[ number_of_pending_entries ].identifier  = directory_entry->previous_directory_identifier;
			pending_entries[ number_of_pending_entries ].is_next     = 0;

			number_of_pending_entries++;
		}
		if( ( directory_entry->sub_directory_identifier != LIBOLECF_SECTOR_IDENTIFIER_UNUSED )
		 && ( directory_entry->sub_directory_identifier != 0 )
		 && ( root_directory_entry->directory_identifier == 0 ) )
		{
			pending_entries[ number_of_pending_entries ].parent_node = directory_tree_node;
			pending_entries[ number_of_pending_entries ].identifier  = directory_entry->sub_directory_identifier;
			pending_entries[ number_of_pending_entries ].is_next     = 0;

			number_of_pending_entries++;
		}
		directory_entry = NULL;

		while( ( directory_entry == NULL )
		    && ( number_of_pending_entries > 0 ) )
		{
			number_of_pending_entries--;

			parent_node          = pending_entries[ number_of_pending_entries ].parent_node;
			directory_identifier = pending_entries[ number_of_pending_entries ].identifier;
			is_next              = pending_entries[ number_of_pending_entries ].is_next;

			result = libolecf_directory_list_get_element_by_identifier(
			          directory_entry_list,
			          directory_identifier,
			          &directory_entry,
			          error );

			if( ( result == -1 )
			 || ( ( result == 0 )
			  &&  ( is_next != 0 ) ) )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
				 "%s: unable to retrieve directory entry: 0x%08" PRIx32 ".",
				 function,
				 directory_identifier );

				goto on_error;
			}
			if( result == 0 )
			{
				directory_entry = NULL;
			}
		}
		if( directory_entry != NULL )
		{
			if( directory_entry->set_in_tree != 0 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_VALUE_ALREADY_SET,
				 "%s: directory entry tree node already set.",
				 function );

				goto on_error;
			}
			if( libcdata_tree_node_initialize(
			     &tree_node,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
				 "%s: unable to create directory tree node.",
				 function );

				goto on_error;
			}
			if( libcdata_tree_node_set_value(
			     tree_node,
			     (intptr_t *) directory_entry,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
				 "%s: unable to set directory tree node value.",
				 function );

				goto on_error;
			}
			if( libcdata_tree_node_insert_node(
			     parent_node,
			     tree_node,
			     (int (*)(intptr_t *, intptr_t *, libcerror_error_t **)) &libolecf_directory_entry_compare,
			     LIBCDATA_INSERT_FLAG_UNIQUE_ENTRIES,
			     error ) != 1 )
			{
				libcerror_error_set(
				 error,
				 LIBCERROR_ERROR_DOMAIN_RUNTIME,
				 LIBCERROR_RUNTIME_ERROR_APPEND_FAILED,
				 "%s: unable to insert directory tree node.",
				 function );

				goto on_error;
			}
			directory_entry->set_in_tree = 1;

			directory_tree_node = tree_node;
			tree_node           = NULL;
		}
	}
	memory_free(
	 pending_entries );

	return( 1 );

on_error:
	if( tree_node != NULL )
	{
		libcdata_tree_node_free(
		 &tree_node,
		 NULL,
		 NULL );
	}
	if( pending_entries != NULL )
	{
		memory_free(
		 pending_entries );
	}
	return( -1 );
}

/* Retrieves the sub node for the specific UTF-8 formatted name
 * Returns 1 if successful, 0 if no such sub node or -1 on error
 */
int libolecf_directory_tree_get_sub_node_by_utf8_name(
     libcdata_tree_node_t *directory_tree_node,
     const uint8_t *utf8_string,
     size_t utf8_string_length,
     uint8_t byte_order,
     libcdata_tree_node_t **sub_directory_tree_node,
     libcerror_error_t **error )
{
	libcdata_tree_node_t *safe_sub_directory_tree_node = NULL;
	libolecf_directory_entry_t *sub_directory_entry    = NULL;
	static char *function                              = "libolecf_directory_tree_get_sub_node_by_utf8_name";
	int number_of_sub_nodex                            = 0;
	int result                                         = 0;
	int sub_node_index                                 = 0;

	if( directory_tree_node == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid directory tree node.",
		 function );

		return( -1 );
	}
	if( sub_directory_tree_node == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid sub directory tree node.",
		 function );

		return( -1 );
	}
	*sub_directory_tree_node = NULL;

	if( libcdata_tree_node_get_number_of_sub_nodes(
	     directory_tree_node,
	     &number_of_sub_nodex,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of sub nodex.",
		 function );

		return( -1 );
	}
	for( sub_node_index = 0;
	     sub_node_index < number_of_sub_nodex;
	     sub_node_index++ )
	{
		if( libcdata_tree_node_get_sub_node_by_index(
		     directory_tree_node,
		     sub_node_index,
		     &safe_sub_directory_tree_node,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve number of sub nodex: %d.",
			 function,
			 sub_node_index );

			return( -1 );
		}
		if( libcdata_tree_node_get_value(
		     safe_sub_directory_tree_node,
		     (intptr_t **) &sub_directory_entry,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve value from sub directory tree node: %d.",
			 function,
			 sub_node_index );

			return( -1 );
		}
		if( sub_directory_entry == NULL )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_VALUE_MISSING,
			 "%s: missing sub directory entry: %d.",
			 function,
			 sub_node_index );

			return( -1 );
		}
		result = libuna_utf8_string_compare_with_utf16_stream(
		          utf8_string,
		          utf8_string_length,
		          sub_directory_entry->name,
		          sub_directory_entry->name_size,
		          byte_order,
		          error );

		if( result == -1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GENERIC,
			 "%s: unable to compare sub directory entry: %d name.",
			 function,
			 sub_node_index );

			return( -1 );
		}
		else if( result == LIBUNA_COMPARE_EQUAL )
		{
			*sub_directory_tree_node = safe_sub_directory_tree_node;

			return( 1 );
		}
	}
	return( 0 );
}

/* Retrieves the sub node for the specific UTF-16 formatted name
 * Returns 1 if successful, 0 if no such sub node or -1 on error
 */
int libolecf_directory_tree_get_sub_node_by_utf16_name(
     libcdata_tree_node_t *directory_tree_node,
     const uint16_t *utf16_string,
     size_t utf16_string_length,
     uint8_t byte_order,
     libcdata_tree_node_t **sub_directory_tree_node,
     libcerror_error_t **error )
{
	libcdata_tree_node_t *safe_sub_directory_tree_node = NULL;
	libolecf_directory_entry_t *sub_directory_entry    = NULL;
	static char *function                              = "libolecf_directory_tree_get_sub_node_by_utf16_name";
	int number_of_sub_nodex                            = 0;
	int result                                         = 0;
	int sub_node_index                                 = 0;

	if( directory_tree_node == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid directory tree node.",
		 function );

		return( -1 );
	}
	if( sub_directory_tree_node == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid sub directory tree node.",
		 function );

		return( -1 );
	}
	*sub_directory_tree_node = NULL;

	if( libcdata_tree_node_get_number_of_sub_nodes(
	     directory_tree_node,
	     &number_of_sub_nodex,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
		 "%s: unable to retrieve number of sub nodex.",
		 function );

		return( -1 );
	}
	for( sub_node_index = 0;
	     sub_node_index < number_of_sub_nodex;
	     sub_node_index++ )
	{
		if( libcdata_tree_node_get_sub_node_by_index(
		     directory_tree_node,
		     sub_node_index,
		     &safe_sub_directory_tree_node,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve number of sub nodex: %d.",
			 function,
			 sub_node_index );

			return( -1 );
		}
		if( libcdata_tree_node_get_value(
		     safe_sub_directory_tree_node,
		     (intptr_t **) &sub_directory_entry,
		     error ) != 1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GET_FAILED,
			 "%s: unable to retrieve value from sub directory tree node: %d.",
			 function,
			 sub_node_index );

			return( -1 );
		}
		if( sub_directory_entry == NULL )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_VALUE_MISSING,
			 "%s: missing sub directory entry: %d.",
			 function,
			 sub_node_index );

			return( -1 );
		}
		result = libuna_utf16_string_compare_with_utf16_stream(
		          utf16_string,
		          utf16_string_length,
		          sub_directory_entry->name,
		          sub_directory_entry->name_size,
		          byte_order,
		          error );

		if( result == -1 )
		{
			libcerror_error_set(
			 error,
			 LIBCERROR_ERROR_DOMAIN_RUNTIME,
			 LIBCERROR_RUNTIME_ERROR_GENERIC,
			 "%s: unable to compare sub directory entry: %d name.",
			 function,
			 sub_node_index );

			return( -1 );
		}
		else if( result == LIBUNA_COMPARE_EQUAL )
		{
			*sub_directory_tree_node = safe_sub_directory_tree_node;

			return( 1 );
		}
	}
	return( 0 );
}

