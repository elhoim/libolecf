/*
 * Tools mount_path_string functions test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "olecf_test_libcerror.h"
#include "olecf_test_libcpath.h"
#include "olecf_test_libolecf.h"
#include "olecf_test_macros.h"
#include "olecf_test_memory.h"
#include "olecf_test_unused.h"

#include "../olecftools/mount_path_string.h"

#if defined( WINAPI ) || defined( __MINGW32__ )
#define ESCAPE_CHARACTER (system_character_t) '^'
#else
#define ESCAPE_CHARACTER (system_character_t) '\\'
#endif

/* Tests the mount_path_string_copy_hexadecimal_to_integer_32_bit function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_path_string_copy_hexadecimal_to_integer_32_bit(
     void )
{
	system_character_t error_string[ 5 ] = { '2', '0', 'Z', '8', 0 };
	system_character_t string[ 5 ]       = { '2', '0', '2', '8', 0 };
	libcerror_error_t *error             = NULL;
	uint32_t value_32bit                 = 0;
	int result                           = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          4,
	          &value_32bit,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_EQUAL_UINT32(
	 "value_32bit",
	 value_32bit,
	 (uint32_t) 0x2028 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          NULL,
	          4,
	          &value_32bit,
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

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          0,
	          &value_32bit,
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

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          (size_t) SSIZE_MAX + 1,
	          &value_32bit,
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

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          string,
	          4,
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

	result = mount_path_string_copy_hexadecimal_to_integer_32_bit(
	          error_string,
	          4,
	          &value_32bit,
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

/* Tests the mount_path_string_copy_from_item_path function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_path_string_copy_from_item_path(
     void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t item_path3[ 5 ]      = { 't', 'e', 0x2028, 't', 0 };
	system_character_t item_path4[ 5 ]      = { 't', 'e', '\\', 't', 0 };
	system_character_t item_path5[ 5 ]      = { 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t expected_path2[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t expected_path3[ 14 ] = { 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '5', 'c', 't', 0 };
	system_character_t expected_path5[ 6 ]  = { 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#else
	system_character_t item_path3[ 7 ]      = { 't', 'e', 0xe2, 0x80, 0xa8, 't', 0 };
	system_character_t item_path4[ 5 ]      = { 't', 'e', LIBCPATH_SEPARATOR, 't', 0 };
	system_character_t item_path5[ 5 ]      = { 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t expected_path2[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t expected_path3[ 14 ] = { 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
#if defined( WINAPI ) || defined( __MINGW32__ )
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '5', 'c', 't', 0 };
#else
	system_character_t expected_path4[ 8 ]  = { 't', 'e', ESCAPE_CHARACTER, 'x', '2', 'f', 't', 0 };
#endif
	system_character_t expected_path5[ 6 ]  = { 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#endif /* defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	system_character_t item_path1[ 5 ]      = { 't', 'e', 's', 't', 0 };
	system_character_t item_path2[ 5 ]      = { 't', 'e', 0x03, 't', 0 };
	system_character_t item_path_nul[ 5 ]   = { 't', 0, 's', 't', 0 };
	system_character_t item_path_hi[ 5 ]    = { 't', 'e', 0x7f, 't', 0 };
	system_character_t expected_path1[ 5 ]  = { 't', 'e', 's', 't', 0 };
	libcerror_error_t *error                = NULL;
	system_character_t *path                = NULL;
	size_t path_size                        = 0;
	int result                              = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path1,
	          4,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path1,
	          5 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path2,
	          4,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path2,
	          8 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path3,
	          4,
	          &error );
#else
	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path3,
	          6,
	          &error );
#endif
	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );
#else
	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 61 );
#endif
	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path3,
	          14 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path4,
	          4,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path4,
	          8 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path5,
	          4,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "path",
	 path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "path_size",
	 path_size,
	 (size_t) 41 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          path,
	          expected_path5,
	          6 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 path );

	path = NULL;

	/* Test error cases
	 */
	result = mount_path_string_copy_from_item_path(
	          NULL,
	          &path_size,
	          item_path1,
	          4,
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

	result = mount_path_string_copy_from_item_path(
	          &path,
	          NULL,
	          item_path1,
	          4,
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

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          NULL,
	          4,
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

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path1,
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

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path1,
	          (size_t) SSIZE_MAX + 1,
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

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path_nul,
	          4,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path_hi,
	          4,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 path );

	path = NULL;

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path1,
	          (size_t) ( ( SSIZE_MAX - 1 ) / ( sizeof( system_character_t ) * 10 ) ) + 1,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_OLECF_TEST_MEMORY )
	olecf_test_malloc_attempts_before_fail = 0;

	result = mount_path_string_copy_from_item_path(
	          &path,
	          &path_size,
	          item_path1,
	          4,
	          &error );

	if( olecf_test_malloc_attempts_before_fail != -1 )
	{
		olecf_test_malloc_attempts_before_fail = -1;

		if( path != NULL )
		{
			memory_free(
			 path );

			path = NULL;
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
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the mount_path_string_copy_to_item_path function
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_path_string_copy_to_item_path(
     void )
{
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	system_character_t expected_item_path3[ 6 ] = { LIBOLECF_SEPARATOR, 't', 'e', 0x2028, 't', 0 };
	system_character_t expected_item_path4[ 6 ] = { LIBOLECF_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t path2[ 9 ]               = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t path3[ 15 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t path4[ 7 ]               = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#else
	system_character_t expected_item_path3[ 8 ] = { LIBOLECF_SEPARATOR, 't', 'e', 0xe2, 0x80, 0xa8, 't', 0 };
	system_character_t expected_item_path4[ 6 ] = { LIBOLECF_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 't', 0 };
	system_character_t path2[ 9 ]               = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'x', '0', '3', 't', 0 };
	system_character_t path3[ 15 ]              = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '2', '0', '2', '8', 't', 0 };
	system_character_t path4[ 7 ]               = { LIBCPATH_SEPARATOR, 't', 'e', ESCAPE_CHARACTER, ESCAPE_CHARACTER, 't', 0 };
#endif

	system_character_t expected_item_path1[ 6 ] = { LIBOLECF_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t expected_item_path2[ 6 ] = { LIBOLECF_SEPARATOR, 't', 'e', 0x03, 't', 0 };
	system_character_t expected_item_path5[ 6 ] = { LIBOLECF_SEPARATOR, 't', 'e', LIBOLECF_SEPARATOR, 't', 0 };
	system_character_t path1[ 6 ]               = { LIBCPATH_SEPARATOR, 't', 'e', 's', 't', 0 };
	system_character_t path5[ 6 ]               = { LIBCPATH_SEPARATOR, 't', 'e', LIBCPATH_SEPARATOR, 't', 0 };
	system_character_t path_rel[ 5 ]            = { 't', 'e', 's', 't', 0 };
	system_character_t path_esc_end[ 3 ]        = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 0 };
	system_character_t path_x_short[ 4 ]        = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 'x', 0 };
	system_character_t path_x_bad[ 6 ]          = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 'x', 'Z', 'Z', 0 };
	system_character_t path_x_oob[ 6 ]          = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 'x', '4', '1', 0 };
	system_character_t path_x_7f[ 6 ]           = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 'x', '7', 'f', 0 };
	system_character_t path_u_short[ 6 ]        = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 'U', '0', '0', 0 };
	system_character_t path_u_bad[ 12 ]         = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', 'Z', 'Z', 'Z', 'Z', 0 };
	system_character_t path_u_oob[ 12 ]         = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 'U', '0', '0', '0', '0', '0', '0', '4', '1', 0 };
	system_character_t path_esc_bad[ 4 ]        = { LIBCPATH_SEPARATOR, ESCAPE_CHARACTER, 'z', 0 };
	libcerror_error_t *error                    = NULL;
	system_character_t *item_path               = NULL;
	size_t item_path_size                       = 0;
	int result                                  = 0;

	/* Test regular cases
	 */
	result = mount_path_string_copy_to_item_path(
	          path1,
	          5,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "item_path",
	 item_path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "item_path_size",
	 item_path_size,
	 (size_t) 6 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          item_path,
	          expected_item_path1,
	          6 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 item_path );

	item_path = NULL;

	result = mount_path_string_copy_to_item_path(
	          path2,
	          8,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "item_path",
	 item_path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "item_path_size",
	 item_path_size,
	 (size_t) 9 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          item_path,
	          expected_item_path2,
	          6 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 item_path );

	item_path = NULL;

	result = mount_path_string_copy_to_item_path(
	          path3,
	          14,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "item_path",
	 item_path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "item_path_size",
	 item_path_size,
	 (size_t) 15 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = memory_compare(
	          item_path,
	          expected_item_path3,
	          6 );
#else
	result = memory_compare(
	          item_path,
	          expected_item_path3,
	          8 );
#endif
	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 item_path );

	item_path = NULL;

	result = mount_path_string_copy_to_item_path(
	          path4,
	          6,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "item_path",
	 item_path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "item_path_size",
	 item_path_size,
	 (size_t) 7 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          item_path,
	          expected_item_path4,
	          6 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 item_path );

	item_path = NULL;

	result = mount_path_string_copy_to_item_path(
	          path5,
	          6,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NOT_NULL(
	 "item_path",
	 item_path );

	OLECF_TEST_ASSERT_EQUAL_SIZE(
	 "item_path_size",
	 item_path_size,
	 (size_t) 7 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          item_path,
	          expected_item_path5,
	          6 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	memory_free(
	 item_path );

	item_path = NULL;

	/* Test error cases
	 */
	result = mount_path_string_copy_to_item_path(
	          NULL,
	          5,
	          &item_path,
	          &item_path_size,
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

	result = mount_path_string_copy_to_item_path(
	          path1,
	          0,
	          &item_path,
	          &item_path_size,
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

	result = mount_path_string_copy_to_item_path(
	          path1,
	          (size_t) SSIZE_MAX + 1,
	          &item_path,
	          &item_path_size,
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

	result = mount_path_string_copy_to_item_path(
	          path1,
	          5,
	          NULL,
	          &item_path_size,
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

	result = mount_path_string_copy_to_item_path(
	          path1,
	          5,
	          &item_path,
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

	/* Valid high control char \x7f
	 */
	result = mount_path_string_copy_to_item_path(
	          path_x_7f,
	          5,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 item_path );

	item_path = NULL;

	/* Relative path, truncated escapes, invalid hex, out-of-bounds escapes
	 */
	result = mount_path_string_copy_to_item_path(
	          path_rel,
	          4,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_item_path(
	          path_esc_end,
	          2,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_item_path(
	          path_x_short,
	          3,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_item_path(
	          path_x_bad,
	          5,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_item_path(
	          path_x_oob,
	          5,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_item_path(
	          path_u_short,
	          5,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_item_path(
	          path_u_bad,
	          11,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_item_path(
	          path_u_oob,
	          11,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = mount_path_string_copy_to_item_path(
	          path_esc_bad,
	          3,
	          &item_path,
	          &item_path_size,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_OLECF_TEST_MEMORY )
	olecf_test_malloc_attempts_before_fail = 0;

	result = mount_path_string_copy_to_item_path(
	          path1,
	          5,
	          &item_path,
	          &item_path_size,
	          &error );

	if( olecf_test_malloc_attempts_before_fail != -1 )
	{
		olecf_test_malloc_attempts_before_fail = -1;

		if( item_path != NULL )
		{
			memory_free(
			 item_path );

			item_path = NULL;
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
#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( item_path != NULL )
	{
		memory_free(
		 item_path );
	}
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( WINAPI ) && !defined( __MINGW32__ )

typedef struct olecf_test_tools_mount_path_string_character olecf_test_tools_mount_path_string_character_t;

struct olecf_test_tools_mount_path_string_character
{
	/* The Unicode character
	 */
	uint32_t unicode_character;

	/* The UTF-8 encoded character
	 */
	uint8_t utf8_string[ 5 ];
};

/* Tests that names with characters that need to be escaped can be converted into a path and back
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_path_string_escaped_characters(
     void )
{
	olecf_test_tools_mount_path_string_character_t characters[ ] = {
		{ 0x00002029UL, { 0xe2, 0x80, 0xa9, 0x00 } },
		{ 0x0000e000UL, { 0xee, 0x80, 0x80, 0x00 } },
		{ 0x0000f8ffUL, { 0xef, 0xa3, 0xbf, 0x00 } },
		{ 0x0000fdd0UL, { 0xef, 0xb7, 0x90, 0x00 } },
		{ 0x0000fddfUL, { 0xef, 0xb7, 0x9f, 0x00 } },
		{ 0x0000fffeUL, { 0xef, 0xbf, 0xbe, 0x00 } },
		{ 0x0001ffffUL, { 0xf0, 0x9f, 0xbf, 0xbf, 0x00 } },
		{ 0x000f0000UL, { 0xf3, 0xb0, 0x80, 0x80, 0x00 } },
		{ 0x000ffffdUL, { 0xf3, 0xbf, 0xbf, 0xbd, 0x00 } },
		{ 0x00100000UL, { 0xf4, 0x80, 0x80, 0x80, 0x00 } },
		{ 0x0010fffdUL, { 0xf4, 0x8f, 0xbf, 0xbd, 0x00 } } };

	char absolute_path[ 16 ];
	char expected_path[ 16 ];
	char item_path_string[ 16 ];

	libcerror_error_t *error = NULL;
	char *item_path          = NULL;
	char *path               = NULL;
	size_t item_path_size    = 0;
	size_t path_size         = 0;
	int character_index      = 0;
	int number_of_characters = (int) ( sizeof( characters ) / sizeof( olecf_test_tools_mount_path_string_character_t ) );
	int print_count          = 0;
	int result               = 0;

	for( character_index = 0;
	     character_index < number_of_characters;
	     character_index++ )
	{
		print_count = narrow_string_snprintf(
		               item_path_string,
		               16,
		               "a%sb",
		               (char *) characters[ character_index ].utf8_string );

		OLECF_TEST_ASSERT_GREATER_THAN_INT(
		 "print_count",
		 print_count,
		 2 );

		print_count = narrow_string_snprintf(
		               expected_path,
		               16,
		               "a\\U%08" PRIx32 "b",
		               characters[ character_index ].unicode_character );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "print_count",
		 print_count,
		 12 );

		result = mount_path_string_copy_from_item_path(
		          &path,
		          &path_size,
		          item_path_string,
		          narrow_string_length(
		           item_path_string ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = narrow_string_compare(
		          path,
		          expected_path,
		          13 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		/* The path passed to copy_to_item_path must be absolute
		 */
		print_count = narrow_string_snprintf(
		               absolute_path,
		               16,
		               "/%s",
		               path );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "print_count",
		 print_count,
		 13 );

		result = mount_path_string_copy_to_item_path(
		          absolute_path,
		          13,
		          &item_path,
		          &item_path_size,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "item_path[ 0 ]",
		 (int) item_path[ 0 ],
		 (int) LIBOLECF_SEPARATOR );

		result = narrow_string_compare(
		          &( item_path[ 1 ] ),
		          item_path_string,
		          narrow_string_length(
		           item_path_string ) + 1 );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 item_path );

		item_path = NULL;

		memory_free(
		 path );

		path = NULL;
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( item_path != NULL )
	{
		memory_free(
		 item_path );
	}
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	return( 0 );
}

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( WINAPI ) && !defined( __MINGW32__ ) */

#if defined( HAVE_OLECF_TEST_MEMORY )

/* Tests the mount_path_string functions with malloc failing
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_path_string_failing_memory(
     void )
{
	system_character_t name[ 4 ]          = { 'a', 0x03, 'b', 0 };
	system_character_t absolute_path[ 4 ] = { LIBCPATH_SEPARATOR, 'a', 'b', 0 };

	libcerror_error_t *error  = NULL;
	system_character_t *path  = NULL;
	size_t path_size          = 0;
	int result                = 0;
	int test_number           = 0;

	for( test_number = 0;
	     test_number < 256;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = mount_path_string_copy_from_item_path(
		          &path,
		          &path_size,
		          name,
		          3,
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

	memory_free(
	 path );

	path = NULL;

	for( test_number = 0;
	     test_number < 256;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = mount_path_string_copy_to_item_path(
		          absolute_path,
		          3,
		          &path,
		          &path_size,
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

	memory_free(
	 path );

	path = NULL;

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( path != NULL )
	{
		memory_free(
		 path );
	}
	return( 0 );
}

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

/* Tests the mount_path_string functions with invalid UTF-8 input
 * and a path that is too long
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_path_string_invalid_input(
     void )
{
	system_character_t name[ 3 ]        = { (system_character_t) 0xc0, (system_character_t) 0xc0, 0 };
	system_character_t path[ 4 ]        = { LIBCPATH_SEPARATOR, (system_character_t) 0xc0, (system_character_t) 0xc0, 0 };

	libcerror_error_t *error            = NULL;
	system_character_t *converted_path  = NULL;
	size_t converted_path_size          = 0;
	int result                          = 0;

	result = mount_path_string_copy_from_item_path(
	          &converted_path,
	          &converted_path_size,
	          name,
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

	result = mount_path_string_copy_to_item_path(
	          path,
	          3,
	          &converted_path,
	          &converted_path_size,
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

	result = mount_path_string_copy_to_item_path(
	          path,
	          (size_t) SSIZE_MAX,
	          &converted_path,
	          &converted_path_size,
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
	 "converted_path",
	 converted_path );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( converted_path != NULL )
	{
		memory_free(
		 converted_path );
	}
	return( 0 );
}

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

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
	 "mount_path_string_copy_hexadecimal_to_integer_32_bit",
	 olecf_test_tools_mount_path_string_copy_hexadecimal_to_integer_32_bit )

	OLECF_TEST_RUN(
	 "mount_path_string_copy_from_item_path",
	 olecf_test_tools_mount_path_string_copy_from_item_path )

	OLECF_TEST_RUN(
	 "mount_path_string_copy_to_item_path",
	 olecf_test_tools_mount_path_string_copy_to_item_path )

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( WINAPI ) && !defined( __MINGW32__ )

	OLECF_TEST_RUN(
	 "mount_path_string_escaped_characters",
	 olecf_test_tools_mount_path_string_escaped_characters );

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) && !defined( WINAPI ) && !defined( __MINGW32__ ) */

#if defined( HAVE_OLECF_TEST_MEMORY )

	OLECF_TEST_RUN(
	 "mount_path_string_failing_memory",
	 olecf_test_tools_mount_path_string_failing_memory );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

#if !defined( HAVE_WIDE_SYSTEM_CHARACTER )

	OLECF_TEST_RUN(
	 "mount_path_string_invalid_input",
	 olecf_test_tools_mount_path_string_invalid_input );

#endif /* !defined( HAVE_WIDE_SYSTEM_CHARACTER ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

