/*
 * Functions for testing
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

#if !defined( _OLECF_TEST_FUNCTIONS_H )
#define _OLECF_TEST_FUNCTIONS_H

#include <common.h>
#include <types.h>

#include "olecf_test_libbfio.h"
#include "olecf_test_libcerror.h"

#if defined( __cplusplus )
extern "C" {
#endif

typedef struct olecf_test_fake_io_handle olecf_test_fake_io_handle_t;

struct olecf_test_fake_io_handle
{
	/* The data, reads beyond the data return 0-byte values
	 */
	const uint8_t *data;

	/* The data size
	 */
	size_t data_size;

	/* The reported size
	 */
	size64_t size;

	/* The current offset
	 */
	off64_t offset;

	/* The number of reads that succeed before a read fails, -1 if none fails
	 */
	int number_of_reads_before_fail;

	/* Value to indicate the handle is open
	 */
	int is_open;

	/* Values to indicate a function should fail
	 */
	int fail_open;
	int fail_close;
	int fail_is_open;
	int fail_get_size;
};

int olecf_test_get_narrow_source(
     const system_character_t *source,
     char *narrow_string,
     size_t narrow_string_size,
     libcerror_error_t **error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

int olecf_test_get_wide_source(
     const system_character_t *source,
     wchar_t *wide_string,
     size_t wide_string_size,
     libcerror_error_t **error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

int olecf_test_open_file_io_handle(
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

int olecf_test_close_file_io_handle(
     libbfio_handle_t **file_io_handle,
     libcerror_error_t **error );

int olecf_test_fake_file_io_handle_initialize(
     libbfio_handle_t **file_io_handle,
     olecf_test_fake_io_handle_t *io_handle,
     const uint8_t *data,
     size_t data_size,
     libcerror_error_t **error );

#if defined( __cplusplus )
}
#endif

#endif /* !defined( _OLECF_TEST_FUNCTIONS_H ) */

