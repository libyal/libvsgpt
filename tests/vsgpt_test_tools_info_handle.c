/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2019-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <system_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsgpt_test_libcerror.h"
#include "vsgpt_test_macros.h"
#include "vsgpt_test_memory.h"
#include "vsgpt_test_unused.h"

#include "../vsgpttools/info_handle.h"

/* Calculates an IEEE CRC-32 checksum over a byte buffer
 * Returns the calculated CRC-32 checksum
 */
static uint32_t vsgpt_test_tools_info_handle_calculate_crc32(
                 const uint8_t *buffer,
                 size_t size )
{
	size_t buffer_offset = 0;
	uint32_t checksum    = 0xffffffffUL;
	uint8_t bit_iterator = 0;

	for( buffer_offset = 0;
	     buffer_offset < size;
	     buffer_offset++ )
	{
		checksum ^= (uint32_t) buffer[ buffer_offset ];

		for( bit_iterator = 0;
		     bit_iterator < 8;
		     bit_iterator++ )
		{
			if( ( checksum & 1 ) != 0 )
			{
				checksum = 0xedb88320UL ^ ( checksum >> 1 );
			}
			else
			{
				checksum >>= 1;
			}
		}
	}
	return( checksum ^ 0xffffffffUL );
}

/* Generates a minimal valid 512-byte sector GPT disk image in memory
 * Returns a pointer to the allocated image data if successful or NULL on error
 */
static uint8_t *vsgpt_test_tools_info_handle_generate_gpt_image(
                 int include_partition,
                 size_t *image_size )
{
	uint8_t *backup_header  = NULL;
	uint8_t *entries_data   = NULL;
	uint8_t *image_data     = NULL;
	uint8_t *primary_header = NULL;
	size_t alloc_size       = 10 * 512;
	uint32_t checksum       = 0;

	if( image_size == NULL )
	{
		return( NULL );
	}
	image_data = (uint8_t *) memory_allocate(
	                          alloc_size );

	if( image_data == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     image_data,
	     0,
	     alloc_size ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	/* Protective MBR at sector 0
	 */
	image_data[ 450 ] = 0xee;
	image_data[ 454 ] = 0x01;
	image_data[ 510 ] = 0x55;
	image_data[ 511 ] = 0xaa;

	entries_data = &( image_data[ 2 * 512 ] );

	if( include_partition != 0 )
	{
		entries_data[ 0 ]  = 0xa2;
		entries_data[ 1 ]  = 0xa0;
		entries_data[ 16 ] = 0x11;
		entries_data[ 17 ] = 0x22;

		byte_stream_copy_from_uint64_little_endian(
		 &( entries_data[ 32 ] ),
		 (uint64_t) 3 );

		byte_stream_copy_from_uint64_little_endian(
		 &( entries_data[ 40 ] ),
		 (uint64_t) 7 );
	}
	checksum = vsgpt_test_tools_info_handle_calculate_crc32(
	            entries_data,
	            512 );

	if( memory_copy(
	     &( image_data[ 8 * 512 ] ),
	     entries_data,
	     512 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	primary_header = &( image_data[ 512 ] );

	if( memory_copy(
	     primary_header,
	     "EFI PART",
	     8 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	byte_stream_copy_from_uint16_little_endian(
	 &( primary_header[ 10 ] ),
	 1 );
	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 12 ] ),
	 92 );
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 24 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 32 ] ),
	 (uint64_t) 9 );
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 40 ] ),
	 (uint64_t) 3 );
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 48 ] ),
	 (uint64_t) 7 );
	primary_header[ 56 ] = 0xde;
	primary_header[ 57 ] = 0xad;
	byte_stream_copy_from_uint64_little_endian(
	 &( primary_header[ 72 ] ),
	 (uint64_t) 2 );
	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 80 ] ),
	 4 );
	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 84 ] ),
	 128 );
	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 88 ] ),
	 checksum );

	checksum = vsgpt_test_tools_info_handle_calculate_crc32(
	            primary_header,
	            92 );

	byte_stream_copy_from_uint32_little_endian(
	 &( primary_header[ 16 ] ),
	 checksum );

	backup_header = &( image_data[ 9 * 512 ] );

	if( memory_copy(
	     backup_header,
	     primary_header,
	     92 ) == NULL )
	{
		memory_free(
		 image_data );

		return( NULL );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( backup_header[ 16 ] ),
	 0 );
	byte_stream_copy_from_uint64_little_endian(
	 &( backup_header[ 24 ] ),
	 (uint64_t) 9 );
	byte_stream_copy_from_uint64_little_endian(
	 &( backup_header[ 32 ] ),
	 (uint64_t) 1 );
	byte_stream_copy_from_uint64_little_endian(
	 &( backup_header[ 72 ] ),
	 (uint64_t) 8 );

	checksum = vsgpt_test_tools_info_handle_calculate_crc32(
	            backup_header,
	            92 );

	byte_stream_copy_from_uint32_little_endian(
	 &( backup_header[ 16 ] ),
	 checksum );

	*image_size = alloc_size;

	return( image_data );
}

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_VSGPT_TEST_MEMORY )
	int number_of_malloc_fail_tests = 2;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSGPT_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		vsgpt_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vsgpt_test_malloc_attempts_before_fail != -1 )
		{
			vsgpt_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test info_handle_initialize with memset failing
		 */
		vsgpt_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( vsgpt_test_memset_attempts_before_fail != -1 )
		{
			vsgpt_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
				 NULL );
			}
		}
		else
		{
			VSGPT_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			VSGPT_TEST_ASSERT_IS_NULL(
			 "info_handle",
			 info_handle );

			VSGPT_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_free function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the info_handle_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_info_handle_signal_abort(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test error cases
	 */
	result = info_handle_signal_abort(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle_guid_value_fprint and info_handle_partition_type_fprint functions
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_info_handle_fprint_helpers(
     void )
{
	uint8_t guid_data[ 16 ]    = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int partition_type         = 0;
	int result                 = 0;

	/* Test error cases with NULL handle
	 */
	result = info_handle_guid_value_fprint(
	          NULL,
	          "GUID",
	          guid_data,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_partition_type_fprint(
	          NULL,
	          0xee,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_partition_fprint(
	          NULL,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_partitions_fprint(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Initialize handle with a temporary output stream
	 */
	notify_stream = tmpfile();

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	/* Test info_handle_guid_value_fprint regular and error cases
	 */
	result = info_handle_guid_value_fprint(
	          info_handle,
	          "GUID",
	          guid_data,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_guid_value_fprint(
	          info_handle,
	          "GUID",
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_VSGPT_TEST_MEMORY )

	/* Test info_handle_guid_value_fprint with malloc failing
	 */
	vsgpt_test_malloc_attempts_before_fail = 0;

	result = info_handle_guid_value_fprint(
	          info_handle,
	          "GUID",
	          guid_data,
	          &error );

	if( vsgpt_test_malloc_attempts_before_fail != -1 )
	{
		vsgpt_test_malloc_attempts_before_fail = -1;
	}
	else
	{
		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_VSGPT_TEST_MEMORY ) */

	/* Test info_handle_partition_type_fprint for all 256 possible type values
	 */
	for( partition_type = 0;
	     partition_type < 256;
	     partition_type++ )
	{
		result = info_handle_partition_type_fprint(
		          info_handle,
		          (uint8_t) partition_type,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test info_handle_partition_fprint with NULL partition
	 */
	result = info_handle_partition_fprint(
	          info_handle,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test info_handle_partitions_fprint on unopened volume
	 */
	result = info_handle_partitions_fprint(
	          info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	return( 0 );
}

/* Tests info_handle_open_input, info_handle_close_input,
 * info_handle_partition_fprint and info_handle_partitions_fprint
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_info_handle_open_close(
     void )
{
	FILE *file_stream          = NULL;
	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	uint8_t *image_data        = NULL;
	size_t image_size          = 0;
	size_t write_count         = 0;
	int include_partition      = 0;
	int result                 = 0;

	/* Test error cases with NULL handle
	 */
	result = info_handle_open_input(
	          NULL,
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          NULL,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test opening a non-existent file and closing an unopened handle
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "vsgpt_test_info_handle_nonexistent_file" ),
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_close_input(
	          info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	notify_stream = tmpfile();

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	info_handle->notify_stream = notify_stream;

	/* Test with synthetic GPT images (0 partitions and 1 partition)
	 */
	for( include_partition = 0;
	     include_partition <= 1;
	     include_partition++ )
	{
		image_data = vsgpt_test_tools_info_handle_generate_gpt_image(
		              include_partition,
		              &image_size );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "image_data",
		 image_data );

		file_stream = file_stream_open(
		               "vsgpt_test_tools_info_handle.raw",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		VSGPT_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		write_count = file_stream_write(
		               file_stream,
		               image_data,
		               image_size );

		VSGPT_TEST_ASSERT_EQUAL_SIZE(
		 "write_count",
		 write_count,
		 image_size );

		result = file_stream_close(
		          file_stream );

		file_stream = NULL;

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		memory_free(
		 image_data );

		image_data = NULL;

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "vsgpt_test_tools_info_handle.raw" ),
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_partitions_fprint(
		          info_handle,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = info_handle_close_input(
		          info_handle,
		          &error );

		VSGPT_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		VSGPT_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	remove(
	 "vsgpt_test_tools_info_handle.raw" );

	result = info_handle_free(
	          &info_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = file_stream_close(
	          notify_stream );

	notify_stream = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	if( image_data != NULL )
	{
		memory_free(
		 image_data );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		file_stream_close(
		 notify_stream );
	}
	remove(
	 "vsgpt_test_tools_info_handle.raw" );

	return( 0 );
}

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc VSGPT_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] VSGPT_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc VSGPT_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] VSGPT_TEST_ATTRIBUTE_UNUSED )
#endif
{
	VSGPT_TEST_UNREFERENCED_PARAMETER( argc )
	VSGPT_TEST_UNREFERENCED_PARAMETER( argv )

	VSGPT_TEST_RUN(
	 "info_handle_initialize",
	 vsgpt_test_tools_info_handle_initialize );

	VSGPT_TEST_RUN(
	 "info_handle_free",
	 vsgpt_test_tools_info_handle_free );

	VSGPT_TEST_RUN(
	 "info_handle_signal_abort",
	 vsgpt_test_tools_info_handle_signal_abort );

	VSGPT_TEST_RUN(
	 "info_handle_fprint_helpers",
	 vsgpt_test_tools_info_handle_fprint_helpers );

	VSGPT_TEST_RUN(
	 "info_handle_open_close",
	 vsgpt_test_tools_info_handle_open_close );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
