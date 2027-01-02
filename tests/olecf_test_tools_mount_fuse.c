/*
 * Tools mount_fuse functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>

#if defined( HAVE_ERRNO_H ) || defined( WINAPI )
#include <errno.h>
#endif

#if defined( HAVE_FCNTL_H ) || defined( WINAPI )
#include <fcntl.h>
#endif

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

#include "../olecftools/mount_file_entry.h"
#include "../olecftools/mount_fuse.h"
#include "../olecftools/mount_handle.h"

/* The mount handle used by the mount_fuse functions
 */
mount_handle_t *olecfmount_mount_handle = NULL;

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )

typedef struct olecf_test_tools_mount_fuse_directory olecf_test_tools_mount_fuse_directory_t;

struct olecf_test_tools_mount_fuse_directory
{
	/* The names of the directory entries, separated by a | character
	 */
	char names[ 512 ];

	/* The length of the names
	 */
	size_t names_length;

	/* The number of entries that are accepted before the filler fails, -1 if it does not fail
	 */
	int number_of_entries_before_fail;
};

/* Fills a directory
 * Returns 0 if successful or 1 if the buffer is full
 */
#if defined( HAVE_LIBFUSE3 )
static int olecf_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info OLECF_TEST_ATTRIBUTE_UNUSED,
            off_t offset OLECF_TEST_ATTRIBUTE_UNUSED,
            enum fuse_fill_dir_flags flags OLECF_TEST_ATTRIBUTE_UNUSED )
#else
static int olecf_test_tools_mount_fuse_filler(
            void *buffer,
            const char *name,
            const mount_fuse_stat_t *stat_info OLECF_TEST_ATTRIBUTE_UNUSED,
            off_t offset OLECF_TEST_ATTRIBUTE_UNUSED )
#endif
{
	olecf_test_tools_mount_fuse_directory_t *directory = (olecf_test_tools_mount_fuse_directory_t *) buffer;
	size_t name_length                                 = 0;

	OLECF_TEST_UNREFERENCED_PARAMETER( stat_info )
	OLECF_TEST_UNREFERENCED_PARAMETER( offset )
#if defined( HAVE_LIBFUSE3 )
	OLECF_TEST_UNREFERENCED_PARAMETER( flags )
#endif
	if( directory->number_of_entries_before_fail == 0 )
	{
		return( 1 );
	}
	if( directory->number_of_entries_before_fail > 0 )
	{
		directory->number_of_entries_before_fail--;
	}
	name_length = narrow_string_length(
	               name );

	if( ( directory->names_length + name_length + 2 ) > 512 )
	{
		return( 1 );
	}
	if( narrow_string_copy(
	     &( directory->names[ directory->names_length ] ),
	     name,
	     name_length ) == NULL )
	{
		return( 1 );
	}
	directory->names_length += name_length;

	directory->names[ directory->names_length++ ] = '|';
	directory->names[ directory->names_length ]   = 0;

	return( 0 );
}

/* Reads a directory
 * Returns the result of mount_fuse_readdir
 */
static int olecf_test_tools_mount_fuse_read_directory(
            const char *path,
            olecf_test_tools_mount_fuse_directory_t *directory,
            struct fuse_file_info *file_info )
{
	directory->names[ 0 ]  = 0;
	directory->names_length = 0;

#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_readdir(
	         path,
	         (void *) directory,
	         &olecf_test_tools_mount_fuse_filler,
	         0,
	         file_info,
	         0 ) );
#else
	return( mount_fuse_readdir(
	         path,
	         (void *) directory,
	         &olecf_test_tools_mount_fuse_filler,
	         0,
	         file_info ) );
#endif
}

/* Retrieves the file stat info
 * Returns the result of mount_fuse_getattr
 */
static int olecf_test_tools_mount_fuse_get_attributes(
            const char *path,
            mount_fuse_stat_t *stat_info )
{
#if defined( HAVE_LIBFUSE3 )
	return( mount_fuse_getattr(
	         path,
	         stat_info,
	         NULL ) );
#else
	return( mount_fuse_getattr(
	         path,
	         stat_info ) );
#endif
}

/* Tests the mount_fuse_set_stat_info and mount_fuse_filldir functions
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_fuse_set_stat_info(
     void )
{
	olecf_test_tools_mount_fuse_directory_t directory;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	if( memory_set(
	     &stat_info,
	     0,
	     sizeof( mount_fuse_stat_t ) ) == NULL )
	{
		goto on_error;
	}
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          1234,
	          0x8124,
	          (int64_t) 1500000000,
	          (int64_t) 2000000000,
	          (int64_t) 3000000000LL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1234 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mode",
	 (int64_t) stat_info.st_mode,
	 (int64_t) 0x8124 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_nlink",
	 (int64_t) stat_info.st_nlink,
	 (int64_t) 1 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime",
	 (int64_t) stat_info.st_atime,
	 (int64_t) 1 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_ctime",
	 (int64_t) stat_info.st_ctime,
	 (int64_t) 2 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mtime",
	 (int64_t) stat_info.st_mtime,
	 (int64_t) 3 );

#if defined( STAT_HAVE_NSEC )
	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_atime_nsec",
	 (int64_t) stat_info.st_atime_nsec,
	 (int64_t) 500000000 );

#endif
	/* A directory has 2 links
	 */
	result = mount_fuse_set_stat_info(
	          &stat_info,
	          0,
	          0x416d,
	          0,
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

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_nlink",
	 (int64_t) stat_info.st_nlink,
	 (int64_t) 2 );

	/* Test error cases
	 */
	result = mount_fuse_set_stat_info(
	          NULL,
	          0,
	          0x8124,
	          0,
	          0,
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

	result = mount_fuse_set_stat_info(
	          &stat_info,
	          (size64_t) UINT64_MAX,
	          0x8124,
	          0,
	          0,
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

	/* Test mount_fuse_filldir without a file entry
	 */
	directory.names[ 0 ]                    = 0;
	directory.names_length                  = 0;
	directory.number_of_entries_before_fail = -1;

	result = mount_fuse_filldir(
	          (void *) &directory,
	          &olecf_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
	          NULL,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 0 );

	result = mount_fuse_filldir(
	          (void *) &directory,
	          NULL,
	          "name",
	          &stat_info,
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

	directory.number_of_entries_before_fail = 0;

	result = mount_fuse_filldir(
	          (void *) &directory,
	          &olecf_test_tools_mount_fuse_filler,
	          "name",
	          &stat_info,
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

/* Tests the mount_fuse functions on a mounted file
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_fuse_functions(
     void )
{
	olecf_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;
	char buffer[ 64 ];

	libcerror_error_t *error         = NULL;
	mount_file_system_t *file_system = NULL;
	libolecf_item_t *olecf_item = NULL;
	int byte_index           = 0;
	int result               = 0;

#if defined( HAVE_OLECF_TEST_MEMORY )
	int number_of_failures   = 0;
	int test_number          = 0;
#endif

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		goto on_error;
	}
	file_info.flags                         = O_RDONLY;
	directory.number_of_entries_before_fail = -1;

	result = olecf_test_data_write_file(
	          "mount_fuse_test.olecf",
	          LIBOLECF_ENDIAN_LITTLE );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &olecfmount_mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = mount_handle_open(
	          olecfmount_mount_handle,
	          _SYSTEM_STRING( "mount_fuse_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	OLECF_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mount_fuse_getattr
	 */
	result = olecf_test_tools_mount_fuse_get_attributes(
	          "/",
	          &stat_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mode & 0x4000",
	 (int64_t) ( stat_info.st_mode & 0x4000 ),
	 (int64_t) 0x4000 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_nlink",
	 (int64_t) stat_info.st_nlink,
	 (int64_t) 2 );

	result = olecf_test_tools_mount_fuse_get_attributes(
	          "/SubStorage/LargeStream",
	          &stat_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_mode & 0x8000",
	 (int64_t) ( stat_info.st_mode & 0x8000 ),
	 (int64_t) 0x8000 );

	OLECF_TEST_ASSERT_EQUAL_INT64(
	 "stat_info.st_size",
	 (int64_t) stat_info.st_size,
	 (int64_t) 1024 );

	result = olecf_test_tools_mount_fuse_get_attributes(
	          "/Missing",
	          &stat_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = olecf_test_tools_mount_fuse_get_attributes(
	          "Missing",
	          &stat_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = olecf_test_tools_mount_fuse_get_attributes(
	          NULL,
	          &stat_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = olecf_test_tools_mount_fuse_get_attributes(
	          "/",
	          NULL );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	/* Test mount_fuse_open, mount_fuse_read and mount_fuse_release
	 */
	result = mount_fuse_open(
	          NULL,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/",
	          NULL );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/Missing",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	file_info.flags = O_WRONLY;

	result = mount_fuse_open(
	          "/SubStorage/LargeStream",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EACCES );

	file_info.flags = O_RDONLY;

	result = mount_fuse_read(
	          "/SubStorage/LargeStream",
	          buffer,
	          64,
	          0,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_open(
	          "/SubStorage/LargeStream",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_open(
	          "/SubStorage/LargeStream",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/SubStorage/LargeStream",
	          buffer,
	          64,
	          256,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 64 );

	for( byte_index = 0;
	     byte_index < 64;
	     byte_index++ )
	{
		OLECF_TEST_ASSERT_EQUAL_INT(
		 "buffer[ byte_index ]",
		 (int) (uint8_t) buffer[ byte_index ],
		 ( ( 256 + byte_index + 0x20 ) & 0xff ) );
	}
	result = mount_fuse_read(
	          "/SubStorage/LargeStream",
	          buffer,
	          64,
	          1000,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 24 );

	result = mount_fuse_read(
	          NULL,
	          buffer,
	          64,
	          0,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/",
	          buffer,
	          (size_t) INT_MAX + 1,
	          0,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/",
	          buffer,
	          64,
	          0,
	          NULL );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_read(
	          "/SubStorage/LargeStream",
	          NULL,
	          64,
	          0,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_release(
	          NULL,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/",
	          NULL );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_release(
	          "/SubStorage/LargeStream",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "file_info.fh",
	 (int) ( file_info.fh != 0 ),
	 0 );

	/* Test mount_fuse_opendir, mount_fuse_readdir and mount_fuse_releasedir
	 */
	result = mount_fuse_opendir(
	          NULL,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/",
	          NULL );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/Missing",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = olecf_test_tools_mount_fuse_read_directory(
	          "/",
	          &directory,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_opendir(
	          "/SubStorage",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = mount_fuse_opendir(
	          "/SubStorage",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = olecf_test_tools_mount_fuse_read_directory(
	          NULL,
	          &directory,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = olecf_test_tools_mount_fuse_read_directory(
	          "/SubStorage",
	          &directory,
	          NULL );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = olecf_test_tools_mount_fuse_read_directory(
	          "/SubStorage",
	          &directory,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = narrow_string_compare(
	          directory.names,
	          ".|..|ShortStream|EmptyStream|LargeStream|",
	          42 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test a filler function that fails on the ".", ".." and first sub entry
	 */
	for( byte_index = 0;
	     byte_index < 3;
	     byte_index++ )
	{
		directory.number_of_entries_before_fail = byte_index;

		result = olecf_test_tools_mount_fuse_read_directory(
		          "/SubStorage",
		          &directory,
		          &file_info );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -EIO );
	}
	directory.number_of_entries_before_fail = -1;

	/* Test mount_fuse_readdir on a file entry without an item
	 */
	olecf_item = ( (mount_file_entry_t *) file_info.fh )->olecf_item;

	( (mount_file_entry_t *) file_info.fh )->olecf_item = NULL;

	result = olecf_test_tools_mount_fuse_read_directory(
	          "/SubStorage",
	          &directory,
	          &file_info );

	( (mount_file_entry_t *) file_info.fh )->olecf_item = olecf_item;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

#if defined( HAVE_OLECF_TEST_MEMORY )

	/* Test mount_fuse_readdir and mount_fuse_getattr with malloc failing
	 */
	for( test_number = 0;
	     test_number < 256;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = olecf_test_tools_mount_fuse_read_directory(
		          "/SubStorage",
		          &directory,
		          &file_info );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		number_of_failures += ( result != 0 );
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 256 );

	/* The number of failures is 0 if malloc could not be made to fail
	 */
	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_failures",
	 ( number_of_failures > 0 ),
	 ( test_number > 0 ) );

	number_of_failures = 0;

	for( test_number = 0;
	     test_number < 256;
	     test_number++ )
	{
		olecf_test_malloc_attempts_before_fail = test_number;

		result = olecf_test_tools_mount_fuse_get_attributes(
		          "/SubStorage/LargeStream",
		          &stat_info );

		if( olecf_test_malloc_attempts_before_fail != -1 )
		{
			olecf_test_malloc_attempts_before_fail = -1;

			break;
		}
		number_of_failures += ( result != 0 );
	}
	OLECF_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 256 );

	/* The number of failures is 0 if malloc could not be made to fail
	 */
	OLECF_TEST_ASSERT_EQUAL_INT(
	 "number_of_failures",
	 ( number_of_failures > 0 ),
	 ( test_number > 0 ) );

#endif /* defined( HAVE_OLECF_TEST_MEMORY ) */

	result = mount_fuse_releasedir(
	          NULL,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/",
	          NULL );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EINVAL );

	result = mount_fuse_releasedir(
	          "/SubStorage",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test mount_fuse_filldir on a file entry without a file system
	 */
	result = mount_handle_get_file_entry_by_path(
	          olecfmount_mount_handle,
	          "/SubStorage",
	          (mount_file_entry_t **) &( file_info.fh ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	file_system = ( (mount_file_entry_t *) file_info.fh )->file_system;

	( (mount_file_entry_t *) file_info.fh )->file_system = NULL;

	result = olecf_test_tools_mount_fuse_read_directory(
	          "/SubStorage",
	          &directory,
	          &file_info );

	( (mount_file_entry_t *) file_info.fh )->file_system = file_system;

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/SubStorage",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( OLECF_TEST_FUNCTION_HOOKS )

	/* Test mount_fuse_destroy with closing the file failing, the mount handle is kept
	 */
	olecf_test_close_attempts_before_fail = 0;

	mount_fuse_destroy(
	 NULL );

	if( olecf_test_close_attempts_before_fail != -1 )
	{
		olecf_test_close_attempts_before_fail = -1;
	}
	else
	{
		OLECF_TEST_ASSERT_IS_NOT_NULL(
		 "olecfmount_mount_handle",
		 olecfmount_mount_handle );

		/* The mount handle cannot be closed a second time
		 */
		result = mount_handle_free(
		          &olecfmount_mount_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_initialize(
		          &olecfmount_mount_handle,
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = mount_handle_open(
		          olecfmount_mount_handle,
		          _SYSTEM_STRING( "mount_fuse_test.olecf" ),
		          &error );

		OLECF_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( OLECF_TEST_FUNCTION_HOOKS ) */

	/* Test mount_fuse_destroy
	 */
	mount_fuse_destroy(
	 NULL );

	OLECF_TEST_ASSERT_IS_NULL(
	 "olecfmount_mount_handle",
	 olecfmount_mount_handle );

	mount_fuse_destroy(
	 NULL );

	(void) remove(
	        "mount_fuse_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_info.fh != 0 )
	{
		mount_file_entry_free(
		 (mount_file_entry_t **) &( file_info.fh ),
		 NULL );
	}
	if( olecfmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &olecfmount_mount_handle,
		 NULL );
	}
	(void) remove(
	        "mount_fuse_test.olecf" );

	return( 0 );
}

/* Tests the mount_fuse functions on a file with an item with an invalid name
 * Returns 1 if successful or 0 if not
 */
int olecf_test_tools_mount_fuse_invalid_name(
     void )
{
	/* A lone high surrogate as the first character of the name of LargeStream,
	 * which is directory entry 6 at offset 1536 + ( 6 * 128 )
	 */
	uint8_t surrogate[ 2 ] = { 0x00, 0xd8 };

	olecf_test_tools_mount_fuse_directory_t directory;
	struct fuse_file_info file_info;
	mount_fuse_stat_t stat_info;

	libcerror_error_t *error = NULL;
	int result               = 0;

	if( memory_set(
	     &file_info,
	     0,
	     sizeof( struct fuse_file_info ) ) == NULL )
	{
		goto on_error;
	}
	file_info.flags                         = O_RDONLY;
	directory.number_of_entries_before_fail = -1;

	result = olecf_test_data_write_patched_file(
	          "mount_fuse_invalid_test.olecf",
	          2304,
	          surrogate,
	          2 );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_initialize(
	          &olecfmount_mount_handle,
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = mount_handle_open(
	          olecfmount_mount_handle,
	          _SYSTEM_STRING( "mount_fuse_invalid_test.olecf" ),
	          &error );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = olecf_test_tools_mount_fuse_get_attributes(
	          "/SubStorage/LargeStream",
	          &stat_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_open(
	          "/SubStorage/LargeStream",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_opendir(
	          "/SubStorage/LargeStream",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -ENOENT );

	result = mount_fuse_opendir(
	          "/SubStorage",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = olecf_test_tools_mount_fuse_read_directory(
	          "/SubStorage",
	          &directory,
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -EIO );

	result = mount_fuse_releasedir(
	          "/SubStorage",
	          &file_info );

	OLECF_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	mount_fuse_destroy(
	 NULL );

	(void) remove(
	        "mount_fuse_invalid_test.olecf" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( olecfmount_mount_handle != NULL )
	{
		mount_handle_free(
		 &olecfmount_mount_handle,
		 NULL );
	}
	(void) remove(
	        "mount_fuse_invalid_test.olecf" );

	return( 0 );
}

#endif /* ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ ) */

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

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )

	OLECF_TEST_RUN(
	 "mount_fuse_set_stat_info",
	 olecf_test_tools_mount_fuse_set_stat_info );

	OLECF_TEST_RUN(
	 "mount_fuse_functions",
	 olecf_test_tools_mount_fuse_functions );

	OLECF_TEST_RUN(
	 "mount_fuse_invalid_name",
	 olecf_test_tools_mount_fuse_invalid_name );

#endif

	return( EXIT_SUCCESS );

#if ( defined( HAVE_LIBFUSE ) || defined( HAVE_LIBFUSE3 ) || defined( HAVE_LIBOSXFUSE ) ) && !defined( __APPLE__ ) && !defined( __CYGWIN__ )

on_error:
	return( EXIT_FAILURE );

#endif
}
