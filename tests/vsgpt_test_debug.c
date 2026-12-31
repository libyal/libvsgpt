/*
 * Library debug functions test program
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
#include <file_stream.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsgpt_test_functions.h"
#include "vsgpt_test_libbfio.h"
#include "vsgpt_test_libcerror.h"
#include "vsgpt_test_libvsgpt.h"
#include "vsgpt_test_macros.h"
#include "vsgpt_test_memory.h"
#include "vsgpt_test_unused.h"

#include "../libvsgpt/libvsgpt_debug.h"
#include "../libvsgpt/libvsgpt_libfguid.h"
#include "../libvsgpt/libvsgpt_libuna.h"

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libvsgpt_debug_print_mbr_partition_entry_flags function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_debug_print_mbr_partition_entry_flags(
     void )
{
	/* Test invocation of function only
	 */
	libvsgpt_debug_print_mbr_partition_entry_flags(
	 0x00 );

	libvsgpt_debug_print_mbr_partition_entry_flags(
	 0x80 );

	return( 1 );
}

/* Tests the libvsgpt_debug_print_guid_value function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_debug_print_guid_value(
     void )
{
	uint8_t byte_stream[ 16 ] = {
		0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08,
		0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f, 0x10 };

	libcerror_error_t *error  = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libvsgpt_debug_print_guid_value(
	          "vsgpt_test_debug_print_guid_value",
	          "guid",
	          byte_stream,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_debug_print_guid_value(
	          "vsgpt_test_debug_print_guid_value",
	          "guid",
	          NULL,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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

	result = libvsgpt_debug_print_guid_value(
	          "vsgpt_test_debug_print_guid_value",
	          "guid",
	          byte_stream,
	          0,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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

	result = libvsgpt_debug_print_guid_value(
	          "vsgpt_test_debug_print_guid_value",
	          "guid",
	          byte_stream,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          0xffffffffUL,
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

	/* Test libvsgpt_debug_print_guid_value with malloc failing
	 */
	vsgpt_test_malloc_attempts_before_fail = 0;

	result = libvsgpt_debug_print_guid_value(
	          "vsgpt_test_debug_print_guid_value",
	          "guid",
	          byte_stream,
	          16,
	          LIBFGUID_ENDIAN_LITTLE,
	          LIBFGUID_STRING_FORMAT_FLAG_USE_LOWER_CASE,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsgpt_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_debug_print_utf16_string_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 'T', 0, 'e', 0, 's', 0, 't', 0 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libvsgpt_debug_print_utf16_string_value(
	          "vsgpt_test_debug_print_utf16_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libvsgpt_debug_print_utf16_string_value(
	          "vsgpt_test_debug_print_utf16_string_value",
	          "name",
	          NULL,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_debug_print_utf16_string_value(
	          "vsgpt_test_debug_print_utf16_string_value",
	          "name",
	          byte_stream,
	          8,
	          -1,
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

	/* Test libvsgpt_debug_print_utf16_string_value with malloc failing
	 */
	vsgpt_test_malloc_attempts_before_fail = 0;

	result = libvsgpt_debug_print_utf16_string_value(
	          "vsgpt_test_debug_print_utf16_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBUNA_ENDIAN_LITTLE,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libvsgpt_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ]               = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
	uint8_t buffer[ 8 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test with offset tracking enabled
	 */
	result = vsgpt_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              8,
	              0,
	              &error );

	VSGPT_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	/* Test regular cases
	 */
	result = libvsgpt_debug_print_read_offsets(
	          file_io_handle,
	          &error );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	VSGPT_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libvsgpt_debug_print_read_offsets(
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

	result = vsgpt_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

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

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	VSGPT_TEST_RUN(
	 "libvsgpt_debug_print_mbr_partition_entry_flags",
	 vsgpt_test_debug_print_mbr_partition_entry_flags );

	VSGPT_TEST_RUN(
	 "libvsgpt_debug_print_guid_value",
	 vsgpt_test_debug_print_guid_value );

	VSGPT_TEST_RUN(
	 "libvsgpt_debug_print_utf16_string_value",
	 vsgpt_test_debug_print_utf16_string_value );

	VSGPT_TEST_RUN(
	 "libvsgpt_debug_print_read_offsets",
	 vsgpt_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBVSGPT_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif
#endif
}
