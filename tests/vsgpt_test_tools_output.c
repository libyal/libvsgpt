/*
 * Tools output functions test program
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
#include <narrow_string.h>
#include <types.h>

#include <stdio.h>

#if defined( HAVE_IO_H ) || defined( WINAPI )
#include <io.h>
#endif

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "vsgpt_test_libcerror.h"
#include "vsgpt_test_macros.h"
#include "vsgpt_test_unused.h"

#include "../vsgpttools/vsgpttools_output.h"

/* Tests the vsgpttools_output_initialize function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_output_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = vsgpttools_output_initialize(
	          _IONBF,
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
	result = vsgpttools_output_initialize(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the vsgpttools_output_copyright_fprint function
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_output_copyright_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream = NULL;
	size_t read_count = 0;
	int result        = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	vsgpttools_output_copyright_fprint(
	 NULL );

	/* Test printing the copyright information
	 */
	file_stream = tmpfile();

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsgpttools_output_copyright_fprint(
	 file_stream );

	rewind(
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSGPT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the vsgpttools_output_version_fprint and vsgpttools_output_version_detailed_fprint functions
 * Returns 1 if successful or 0 if not
 */
int vsgpt_test_tools_output_version_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream  = NULL;
	size_t read_count  = 0;
	int compare_result = 0;
	int result         = 0;

	/* Test error cases
	 * The functions should return without printing anything
	 */
	vsgpttools_output_version_fprint(
	 NULL,
	 "vsgpttest" );

	vsgpttools_output_version_fprint(
	 stdout,
	 NULL );

	vsgpttools_output_version_detailed_fprint(
	 NULL,
	 "vsgpttest" );

	vsgpttools_output_version_detailed_fprint(
	 stdout,
	 NULL );

	/* Test printing the version information
	 */
	file_stream = tmpfile();

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsgpttools_output_version_fprint(
	 file_stream,
	 "vsgpttest" );

	rewind(
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSGPT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "vsgpttest",
	                  9 );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test printing the detailed version information
	 */
	file_stream = tmpfile();

	VSGPT_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	vsgpttools_output_version_detailed_fprint(
	 file_stream,
	 "vsgpttest" );

	rewind(
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	VSGPT_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "vsgpttest",
	                  9 );

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	VSGPT_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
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
	 "vsgpttools_output_initialize",
	 vsgpt_test_tools_output_initialize );

	VSGPT_TEST_RUN(
	 "vsgpttools_output_copyright_fprint",
	 vsgpt_test_tools_output_copyright_fprint );

	VSGPT_TEST_RUN(
	 "vsgpttools_output_version_fprint",
	 vsgpt_test_tools_output_version_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
