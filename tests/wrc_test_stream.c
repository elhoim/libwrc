/*
 * Library stream type test program
 *
 * Copyright (C) 2011-2026, Joachim Metz <joachim.metz@gmail.com>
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
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "wrc_test_functions.h"
#include "wrc_test_getopt.h"
#include "wrc_test_libbfio.h"
#include "wrc_test_libcdata.h"
#include "wrc_test_libcerror.h"
#include "wrc_test_libwrc.h"
#include "wrc_test_macros.h"
#include "wrc_test_memory.h"
#include "wrc_test_unused.h"

#include "../libwrc/libwrc_definitions.h"
#include "../libwrc/libwrc_resource_node_entry.h"
#include "../libwrc/libwrc_resource_node_tree.h"
#include "../libwrc/libwrc_stream.h"

#if !defined( LIBWRC_HAVE_BFIO )

LIBWRC_EXTERN \
int libwrc_stream_open_file_io_handle(
     libwrc_stream_t *stream,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libwrc_error_t **error );

#endif /* !defined( LIBWRC_HAVE_BFIO ) */

#if defined( HAVE_WIDE_SYSTEM_CHARACTER ) && SIZEOF_WCHAR_T != 2 && SIZEOF_WCHAR_T != 4
#error Unsupported size of wchar_t
#endif

/* Define to make wrc_test_stream generate verbose output
#define WRC_TEST_STREAM_VERBOSE
 */

uint8_t wrc_test_stream_data1[ 322 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x15, 0x00,
	0x14, 0x01, 0x00, 0x80, 0xd0, 0x00, 0x00, 0x80, 0x1c, 0x01, 0x00, 0x80, 0xd0, 0x00, 0x00, 0x80,
	0x38, 0x01, 0x00, 0x80, 0xd0, 0x00, 0x00, 0x80, 0x01, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x02, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x03, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x04, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x05, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x06, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x07, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x08, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x09, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x0a, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x0b, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x0c, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x0e, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x10, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x11, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x13, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x14, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x15, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x16, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x17, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80, 0x18, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x80,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x01, 0x00, 0x00, 0x00, 0xe8, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x09, 0x04, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
	0x10, 0x11, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x02, 0x03, 0x04, 0x03, 0x00, 0x4d, 0x00, 0x55, 0x00, 0x49, 0x00, 0x0d, 0x00, 0x57, 0x00,
	0x45, 0x00, 0x56, 0x00, 0x54, 0x00, 0x5f, 0x00, 0x54, 0x00, 0x45, 0x00, 0x4d, 0x00, 0x50, 0x00,
	0x4c, 0x00, 0x41, 0x00, 0x54, 0x00, 0x45, 0x00, 0x04, 0x00, 0x74, 0x00, 0x65, 0x00, 0x73, 0x00,
	0x74, 0x00 };

uint8_t wrc_test_stream_data2[ 88 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x03, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x30, 0x00, 0x00, 0x80,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x09, 0x04, 0x00, 0x00, 0x48, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t wrc_test_stream_error_data1[ 48 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x80 };

uint8_t wrc_test_stream_error_data2[ 24 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x01, 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x80 };

uint8_t wrc_test_stream_error_data3[ 16 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0x00, 0xff, 0x00 };

/* Creates and opens a source stream
 * Returns 1 if successful or -1 on error
 */
int wrc_test_stream_open_source(
     libwrc_stream_t **stream,
     libbfio_handle_t *file_io_handle,
     uint32_t virtual_address,
     libcerror_error_t **error )
{
	static char *function = "wrc_test_stream_open_source";
	int result            = 0;

	if( stream == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid stream.",
		 function );

		return( -1 );
	}
	if( file_io_handle == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid file IO handle.",
		 function );

		return( -1 );
	}
	if( libwrc_stream_initialize(
	     stream,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_INITIALIZE_FAILED,
		 "%s: unable to initialize stream.",
		 function );

		goto on_error;
	}
	if( libwrc_stream_set_virtual_address(
	     *stream,
	     virtual_address,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_SET_FAILED,
		 "%s: unable to set virtual address.",
		 function );

		goto on_error;
	}
	result = libwrc_stream_open_file_io_handle(
	          *stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          error );

	if( result != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_OPEN_FAILED,
		 "%s: unable to open stream.",
		 function );

		goto on_error;
	}
	return( 1 );

on_error:
	if( *stream != NULL )
	{
		libwrc_stream_free(
		 stream,
		 NULL );
	}
	return( -1 );
}

/* Closes and frees a source stream
 * Returns 1 if successful or -1 on error
 */
int wrc_test_stream_close_source(
     libwrc_stream_t **stream,
     libcerror_error_t **error )
{
	static char *function = "wrc_test_stream_close_source";
	int result            = 0;

	if( stream == NULL )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_ARGUMENTS,
		 LIBCERROR_ARGUMENT_ERROR_INVALID_VALUE,
		 "%s: invalid stream.",
		 function );

		return( -1 );
	}
	if( libwrc_stream_close(
	     *stream,
	     error ) != 0 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_IO,
		 LIBCERROR_IO_ERROR_CLOSE_FAILED,
		 "%s: unable to close stream.",
		 function );

		result = -1;
	}
	if( libwrc_stream_free(
	     stream,
	     error ) != 1 )
	{
		libcerror_error_set(
		 error,
		 LIBCERROR_ERROR_DOMAIN_RUNTIME,
		 LIBCERROR_RUNTIME_ERROR_FINALIZE_FAILED,
		 "%s: unable to free stream.",
		 function );

		result = -1;
	}
	return( result );
}

/* Tests the libwrc_stream_initialize function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libwrc_stream_t *stream         = NULL;
	int result                      = 0;

#if defined( HAVE_WRC_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_initialize(
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	stream = (libwrc_stream_t *) 0x12345678UL;

	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	stream = NULL;

#if defined( HAVE_WRC_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libwrc_stream_initialize with malloc failing
		 */
		wrc_test_malloc_attempts_before_fail = test_number;

		result = libwrc_stream_initialize(
		          &stream,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			if( stream != NULL )
			{
				libwrc_stream_free(
				 &stream,
				 NULL );
			}
		}
		else
		{
			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WRC_TEST_ASSERT_IS_NULL(
			 "stream",
			 stream );

			WRC_TEST_ASSERT_IS_NOT_NULL(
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
		/* Test libwrc_stream_initialize with memset failing
		 */
		wrc_test_memset_attempts_before_fail = test_number;

		result = libwrc_stream_initialize(
		          &stream,
		          &error );

		if( wrc_test_memset_attempts_before_fail != -1 )
		{
			wrc_test_memset_attempts_before_fail = -1;

			if( stream != NULL )
			{
				libwrc_stream_free(
				 &stream,
				 NULL );
			}
		}
		else
		{
			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WRC_TEST_ASSERT_IS_NULL(
			 "stream",
			 stream );

			WRC_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libwrc_stream_free function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libwrc_stream_free(
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_open function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open(
     const system_character_t *source,
     uint32_t virtual_address )
{
	char narrow_source[ 256 ];

	libcerror_error_t *error = NULL;
	libwrc_stream_t *stream  = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = wrc_test_get_narrow_source(
	          source,
	          narrow_source,
	          256,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_set_virtual_address(
	          stream,
	          virtual_address,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open with non-existent file
	 */
	result = libwrc_stream_open(
	          stream,
	          "non_existent_wrc_test_stream_file",
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open
	 */
	result = libwrc_stream_open(
	          stream,
	          narrow_source,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_open(
	          NULL,
	          narrow_source,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open(
	          stream,
	          NULL,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open(
	          stream,
	          narrow_source,
	          -1,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libwrc_stream_open(
	          stream,
	          narrow_source,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

#if defined( HAVE_WIDE_CHARACTER_TYPE )

/* Tests the libwrc_stream_open_wide function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open_wide(
     const system_character_t *source,
     uint32_t virtual_address )
{
	wchar_t wide_source[ 256 ];

	libcerror_error_t *error = NULL;
	libwrc_stream_t *stream  = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = wrc_test_get_wide_source(
	          source,
	          wide_source,
	          256,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_set_virtual_address(
	          stream,
	          virtual_address,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open with non-existent file
	 */
	result = libwrc_stream_open_wide(
	          stream,
	          L"non_existent_wrc_test_stream_file",
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open
	 */
	result = libwrc_stream_open_wide(
	          stream,
	          wide_source,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_open_wide(
	          NULL,
	          wide_source,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_wide(
	          stream,
	          NULL,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_wide(
	          stream,
	          wide_source,
	          -1,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libwrc_stream_open_wide(
	          stream,
	          wide_source,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

/* Tests the libwrc_stream_open_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open_file_io_handle(
     const system_character_t *source,
     uint32_t virtual_address )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libwrc_stream_t *stream          = NULL;
	size_t source_length             = 0;
	int result                       = 0;

	/* Initialize test
	 */
	result = libbfio_file_initialize(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	source_length = system_string_length(
	                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libbfio_file_set_name_wide(
	          file_io_handle,
	          source,
	          source_length,
	          &error );
#else
	result = libbfio_file_set_name(
	          file_io_handle,
	          source,
	          source_length,
	          &error );
#endif
	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_set_virtual_address(
	          stream,
	          virtual_address,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          NULL,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          -1,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test open when already opened
	 */
	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libwrc_stream_close function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_close(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libwrc_stream_close(
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_open and libwrc_stream_close functions
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open_close(
     const system_character_t *source,
     uint32_t virtual_address )
{
	libcerror_error_t *error = NULL;
	libwrc_stream_t *stream  = NULL;
	int result               = 0;

	/* Initialize test
	 */
	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_set_virtual_address(
	          stream,
	          virtual_address,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libwrc_stream_open_wide(
	          stream,
	          source,
	          LIBWRC_OPEN_READ,
	          &error );
#else
	result = libwrc_stream_open(
	          stream,
	          source,
	          LIBWRC_OPEN_READ,
	          &error );
#endif

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_close(
	          stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open and close a second time to validate clean up on close
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	result = libwrc_stream_open_wide(
	          stream,
	          source,
	          LIBWRC_OPEN_READ,
	          &error );
#else
	result = libwrc_stream_open(
	          stream,
	          source,
	          LIBWRC_OPEN_READ,
	          &error );
#endif

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_close(
	          stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Clean up
	 */
	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	return( 0 );
}

/* Tests the libwrc_stream_signal_abort function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_signal_abort(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_signal_abort(
	          stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_signal_abort(
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_get_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_get_ascii_codepage(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error = NULL;
	int ascii_codepage       = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_ascii_codepage(
	          stream,
	          &ascii_codepage,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_get_ascii_codepage(
	          NULL,
	          &ascii_codepage,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_ascii_codepage(
	          stream,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_set_ascii_codepage function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_set_ascii_codepage(
     libwrc_stream_t *stream )
{
	int supported_codepages[ 15 ] = {
		LIBWRC_CODEPAGE_ASCII,
		LIBWRC_CODEPAGE_WINDOWS_874,
		LIBWRC_CODEPAGE_WINDOWS_932,
		LIBWRC_CODEPAGE_WINDOWS_936,
		LIBWRC_CODEPAGE_WINDOWS_949,
		LIBWRC_CODEPAGE_WINDOWS_950,
		LIBWRC_CODEPAGE_WINDOWS_1250,
		LIBWRC_CODEPAGE_WINDOWS_1251,
		LIBWRC_CODEPAGE_WINDOWS_1252,
		LIBWRC_CODEPAGE_WINDOWS_1253,
		LIBWRC_CODEPAGE_WINDOWS_1254,
		LIBWRC_CODEPAGE_WINDOWS_1255,
		LIBWRC_CODEPAGE_WINDOWS_1256,
		LIBWRC_CODEPAGE_WINDOWS_1257,
		LIBWRC_CODEPAGE_WINDOWS_1258 };

	int unsupported_codepages[ 17 ] = {
		LIBWRC_CODEPAGE_ISO_8859_1,
		LIBWRC_CODEPAGE_ISO_8859_2,
		LIBWRC_CODEPAGE_ISO_8859_3,
		LIBWRC_CODEPAGE_ISO_8859_4,
		LIBWRC_CODEPAGE_ISO_8859_5,
		LIBWRC_CODEPAGE_ISO_8859_6,
		LIBWRC_CODEPAGE_ISO_8859_7,
		LIBWRC_CODEPAGE_ISO_8859_8,
		LIBWRC_CODEPAGE_ISO_8859_9,
		LIBWRC_CODEPAGE_ISO_8859_10,
		LIBWRC_CODEPAGE_ISO_8859_11,
		LIBWRC_CODEPAGE_ISO_8859_13,
		LIBWRC_CODEPAGE_ISO_8859_14,
		LIBWRC_CODEPAGE_ISO_8859_15,
		LIBWRC_CODEPAGE_ISO_8859_16,
		LIBWRC_CODEPAGE_KOI8_R,
		LIBWRC_CODEPAGE_KOI8_U };

	libcerror_error_t *error = NULL;
	int codepage             = 0;
	int index                = 0;
	int result               = 0;

	/* Test set ASCII codepage
	 */
	for( index = 0;
	     index < 15;
	     index++ )
	{
		codepage = supported_codepages[ index ];

		result = libwrc_stream_set_ascii_codepage(
		          stream,
		          codepage,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libwrc_stream_set_ascii_codepage(
	          NULL,
	          LIBWRC_CODEPAGE_ASCII,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	for( index = 0;
	     index < 17;
	     index++ )
	{
		codepage = unsupported_codepages[ index ];

		result = libwrc_stream_set_ascii_codepage(
		          stream,
		          codepage,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Clean up
	 */
	result = libwrc_stream_set_ascii_codepage(
	          stream,
	          LIBWRC_CODEPAGE_WINDOWS_1252,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libwrc_stream_get_virtual_address function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_get_virtual_address(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error = NULL;
	uint32_t virtual_address = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_virtual_address(
	          stream,
	          &virtual_address,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_get_virtual_address(
	          NULL,
	          &virtual_address,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_virtual_address(
	          stream,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_get_number_of_resources function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_get_number_of_resources(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error = NULL;
	int number_of_resources  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_number_of_resources(
	          stream,
	          &number_of_resources,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_get_number_of_resources(
	          NULL,
	          &number_of_resources,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_number_of_resources(
	          stream,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_get_resource_by_index function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_get_resource_by_index(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error    = NULL;
	libwrc_resource_t *resource = NULL;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_resource_by_index(
	          stream,
	          0,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource",
	 resource );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_resource_free(
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "resource",
	 resource );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_get_resource_by_index(
	          NULL,
	          0,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_index(
	          stream,
	          -1,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_index(
	          stream,
	          0,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	resource = (libwrc_resource_t *) 0x12345678UL;

	result = libwrc_stream_get_resource_by_index(
	          stream,
	          0,
	          &resource,
	          &error );

	resource = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_get_resource_by_identifier function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_get_resource_by_identifier(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error    = NULL;
	libwrc_resource_t *resource = NULL;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_resource_by_identifier(
	          stream,
	          0x0000038eUL,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result == 0 )
	{
		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	else
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "resource",
		 resource );
	}
	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( resource != NULL )
	{
		result = libwrc_resource_free(
		          &resource,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libwrc_stream_get_resource_by_identifier(
	          stream,
	          0x00000010UL,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result == 0 )
	{
		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	else
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "resource",
		 resource );
	}
	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( resource != NULL )
	{
		result = libwrc_resource_free(
		          &resource,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libwrc_stream_get_resource_by_identifier(
	          NULL,
	          0x0000038eUL,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_identifier(
	          stream,
	          0x0000038eUL,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	resource = (libwrc_resource_t *) 0x12345678UL;

	result = libwrc_stream_get_resource_by_identifier(
	          stream,
	          0x0000038eUL,
	          &resource,
	          &error );

	resource = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_get_resource_by_type function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_get_resource_by_type(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error    = NULL;
	libwrc_resource_t *resource = NULL;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_resource_by_type(
	          stream,
	          0x0000038eUL,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result == 0 )
	{
		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	else
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "resource",
		 resource );
	}
	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( resource != NULL )
	{
		result = libwrc_resource_free(
		          &resource,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	result = libwrc_stream_get_resource_by_type(
	          stream,
	          LIBWRC_RESOURCE_TYPE_VERSION,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result == 0 )
	{
		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	else
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "resource",
		 resource );
	}
	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( resource != NULL )
	{
		result = libwrc_resource_free(
		          &resource,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libwrc_stream_get_resource_by_type(
	          NULL,
	          0x0000038eUL,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_type(
	          stream,
	          0x0000038eUL,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	resource = (libwrc_resource_t *) 0x12345678UL;

	result = libwrc_stream_get_resource_by_type(
	          stream,
	          0x0000038eUL,
	          &resource,
	          &error );

	resource = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_set_virtual_address function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_set_virtual_address(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error          = NULL;
	uint32_t original_virtual_address = 0;
	uint32_t virtual_address          = 0;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_virtual_address(
	          stream,
	          &original_virtual_address,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_set_virtual_address(
	          stream,
	          0x00010000UL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_get_virtual_address(
	          stream,
	          &virtual_address,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_EQUAL_UINT32(
	 "virtual_address",
	 virtual_address,
	 (uint32_t) 0x00010000UL );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Restore the original virtual address
	 */
	result = libwrc_stream_set_virtual_address(
	          stream,
	          original_virtual_address,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_set_virtual_address(
	          NULL,
	          0x00010000UL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_get_resource_by_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_get_resource_by_utf8_name(
     libwrc_stream_t *stream )
{
	libcerror_error_t *error    = NULL;
	libwrc_resource_t *resource = NULL;
	int result                  = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_resource_by_utf8_name(
	          stream,
	          (const uint8_t *) "test",
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result == 0 )
	{
		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	else
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "resource",
		 resource );
	}
	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( resource != NULL )
	{
		result = libwrc_resource_free(
		          &resource,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libwrc_stream_get_resource_by_utf8_name(
	          NULL,
	          (const uint8_t *) "test",
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_utf8_name(
	          stream,
	          (const uint8_t *) "not_found",
	          9,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "resource",
	 resource );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_get_resource_by_utf8_name(
	          stream,
	          (const uint8_t *) "not_found",
	          9,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	resource = (libwrc_resource_t *) 0x12345678UL;

	result = libwrc_stream_get_resource_by_utf8_name(
	          stream,
	          (const uint8_t *) "not_found",
	          9,
	          &resource,
	          &error );

	resource = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_get_resource_by_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_get_resource_by_utf16_name(
     libwrc_stream_t *stream )
{
	uint16_t not_found_utf16_name[ 10 ] = { 'n', 'o', 't', '_', 'f', 'o', 'u', 'n', 'd', 0x0000 };
	uint16_t utf16_name[ 5 ]            = { 't', 'e', 's', 't', 0x0000 };

	libcerror_error_t *error            = NULL;
	libwrc_resource_t *resource         = NULL;
	int result                          = 0;

	/* Test regular cases
	 */
	result = libwrc_stream_get_resource_by_utf16_name(
	          stream,
	          utf16_name,
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_NOT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	if( result == 0 )
	{
		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	else
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "resource",
		 resource );
	}
	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( resource != NULL )
	{
		result = libwrc_resource_free(
		          &resource,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test error cases
	 */
	result = libwrc_stream_get_resource_by_utf16_name(
	          NULL,
	          utf16_name,
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_utf16_name(
	          stream,
	          not_found_utf16_name,
	          9,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "resource",
	 resource );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_get_resource_by_utf16_name(
	          stream,
	          not_found_utf16_name,
	          9,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	resource = (libwrc_resource_t *) 0x12345678UL;

	result = libwrc_stream_get_resource_by_utf16_name(
	          stream,
	          not_found_utf16_name,
	          9,
	          &resource,
	          &error );

	resource = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libwrc_stream_open_file_io_handle function with an in-memory buffer
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open_file_io_handle_memory(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libwrc_stream_t *stream          = NULL;
	int result                       = 0;

	/* Test libwrc_stream_open error cases
	 */
	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_open(
	          NULL,
	          "nonexistent",
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open(
	          stream,
	          NULL,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open(
	          stream,
	          "nonexistent",
	          LIBWRC_OPEN_WRITE,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

	result = libwrc_stream_open_wide(
	          NULL,
	          L"nonexistent",
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_wide(
	          stream,
	          NULL,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_wide(
	          stream,
	          L"nonexistent",
	          LIBWRC_OPEN_WRITE,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

	/* Initialize memory range handle
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          wrc_test_stream_data1,
	          322,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_set_virtual_address(
	          stream,
	          0x00001000UL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test open
	 */
	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_stream_open_file_io_handle(
	          NULL,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          NULL,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_WRITE,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_close(
	          stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: virtual address out of bounds for data descriptor
	 */
	result = libwrc_stream_set_virtual_address(
	          stream,
	          0x00008000UL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_set_virtual_address(
	          stream,
	          0x00001000UL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error case: excessive recursion depth
	 */
	result = libbfio_memory_range_set(
	          file_io_handle,
	          wrc_test_stream_error_data1,
	          48,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case: sub-node offset out of bounds
	 */
	result = libbfio_memory_range_set(
	          file_io_handle,
	          wrc_test_stream_error_data2,
	          24,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error case: number of entries exceeds stream size
	 */
	result = libbfio_memory_range_set(
	          file_io_handle,
	          wrc_test_stream_error_data3,
	          16,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test error cases on libwrc_stream_open and libwrc_stream_close
	 */
	result = libwrc_stream_open(
	          NULL,
	          "non_existent_file",
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open(
	          stream,
	          NULL,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open(
	          stream,
	          "non_existent_file",
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_close(
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_close(
	          stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

/* Tests the libwrc_internal_stream_open_read and libwrc_resource_node_tree_read_node functions
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open_read(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libwrc_stream_t *stream          = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_io_handle",
	 file_io_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          wrc_test_stream_data1,
	          322,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_internal_stream_open_read(
	          NULL,
	          file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_internal_stream_open_read(
	          (libwrc_internal_stream_t *) stream,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_resource_node_tree_read_node(
	          ( (libwrc_internal_stream_t *) stream )->resources_root_node,
	          NULL,
	          file_io_handle,
	          0,
	          1,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_resource_node_tree_read_node(
	          ( (libwrc_internal_stream_t *) stream )->resources_root_node,
	          ( (libwrc_internal_stream_t *) stream )->io_handle,
	          file_io_handle,
	          0,
	          0,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_resource_node_tree_read_node(
	          NULL,
	          ( (libwrc_internal_stream_t *) stream )->io_handle,
	          file_io_handle,
	          0,
	          1,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "stream",
	 stream );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "file_io_handle",
	 file_io_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Opens a stream on data in a memory range
 * Returns 1 if successful, 0 if the stream could not be opened or -1 on error
 */
int wrc_test_stream_open_memory_data(
     libwrc_stream_t **stream,
     libbfio_handle_t **file_io_handle,
     uint8_t *data,
     size_t data_size,
     uint32_t virtual_address )
{
	if( ( libbfio_memory_range_initialize(
	       file_io_handle,
	       NULL ) != 1 )
	 || ( libbfio_memory_range_set(
	       *file_io_handle,
	       data,
	       data_size,
	       NULL ) != 1 )
	 || ( libwrc_stream_initialize(
	       stream,
	       NULL ) != 1 )
	 || ( libwrc_stream_set_virtual_address(
	       *stream,
	       virtual_address,
	       NULL ) != 1 ) )
	{
		return( -1 );
	}
	if( libwrc_stream_open_file_io_handle(
	     *stream,
	     *file_io_handle,
	     LIBWRC_OPEN_READ,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	return( 1 );
}

/* Frees a stream and its file IO handle
 */
void wrc_test_stream_free_memory_data(
      libwrc_stream_t **stream,
      libbfio_handle_t **file_io_handle )
{
	if( *stream != NULL )
	{
		libwrc_stream_free(
		 stream,
		 NULL );
	}
	if( *file_io_handle != NULL )
	{
		libbfio_handle_free(
		 file_io_handle,
		 NULL );
	}
}

/* Tests opening a stream with a damaged resource node tree
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open_damaged_data(
     void )
{
	uint8_t data[ 88 ];

	/* Every entry sets the byte at offset to byte_value and uses data_size bytes
	 */
	struct
	{
		size_t data_size;
		size_t offset;
		uint8_t byte_value;
	}
	damages[ 6 ] = {
		/* Number of node entries exceeds the data size */
		{ 16, 0, 0x00 },
		/* Sub node offset before the node entries and out of bounds */
		{ 88, 20, 0x00 },
		{ 88, 20, 0xff },
		/* Truncated data descriptor */
		{ 88, 68, 84 },
		/* Data descriptor size exceeds the stream size */
		{ 88, 76, 0xff },
		/* Named entry with an empty name */
		{ 88, 19, 0x80 } };

	libbfio_handle_t *file_io_handle = NULL;
	libwrc_stream_t *stream          = NULL;
	int damage_index                 = 0;
	int number_of_resources          = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = wrc_test_stream_open_memory_data(
	          &stream,
	          &file_io_handle,
	          wrc_test_stream_data2,
	          88,
	          0 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libwrc_stream_get_number_of_resources(
	          stream,
	          &number_of_resources,
	          NULL );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "number_of_resources",
	 number_of_resources,
	 1 );

	wrc_test_stream_free_memory_data(
	 &stream,
	 &file_io_handle );

	/* Test error cases
	 */
	for( damage_index = 0;
	     damage_index < 6;
	     damage_index++ )
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 memory_copy(
		  data,
		  wrc_test_stream_data2,
		  88 ) );

		data[ damages[ damage_index ].offset ] = damages[ damage_index ].byte_value;

		result = wrc_test_stream_open_memory_data(
		          &stream,
		          &file_io_handle,
		          data,
		          damages[ damage_index ].data_size,
		          0 );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		wrc_test_stream_free_memory_data(
		 &stream,
		 &file_io_handle );
	}
	return( 1 );

on_error:
	wrc_test_stream_free_memory_data(
	 &stream,
	 &file_io_handle );

	return( 0 );
}

#if defined( HAVE_WRC_TEST_MEMORY )

/* Tests opening a stream with a memory function failing at every possible call
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open_memory_failures(
     void )
{
	int *attempts_before_fail[ 3 ] = {
		&wrc_test_malloc_attempts_before_fail,
		&wrc_test_memcpy_attempts_before_fail,
		&wrc_test_memset_attempts_before_fail };

	libbfio_handle_t *file_io_handle = NULL;
	libwrc_stream_t *stream          = NULL;
	int function_index               = 0;
	int result                       = 0;
	int test_number                  = 0;

#if defined( OPTIMIZATION_DISABLED )
	int number_of_functions          = 3;
#else
	int number_of_functions          = 1;
#endif

	for( function_index = 0;
	     function_index < number_of_functions;
	     function_index++ )
	{
		for( test_number = 0;
		     test_number < 1000;
		     test_number++ )
		{
			result = libbfio_memory_range_initialize(
			          &file_io_handle,
			          NULL );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libbfio_memory_range_set(
			          file_io_handle,
			          wrc_test_stream_data1,
			          322,
			          NULL );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libwrc_stream_initialize(
			          &stream,
			          NULL );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libwrc_stream_set_virtual_address(
			          stream,
			          0x1000,
			          NULL );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			*( attempts_before_fail[ function_index ] ) = test_number;

			result = libwrc_stream_open_file_io_handle(
			          stream,
			          file_io_handle,
			          LIBWRC_OPEN_READ,
			          NULL );

			if( *( attempts_before_fail[ function_index ] ) != -1 )
			{
				*( attempts_before_fail[ function_index ] ) = -1;

				WRC_TEST_ASSERT_EQUAL_INT(
				 "result",
				 result,
				 1 );

				wrc_test_stream_free_memory_data(
				 &stream,
				 &file_io_handle );

				break;
			}
			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			wrc_test_stream_free_memory_data(
			 &stream,
			 &file_io_handle );
		}
		WRC_TEST_ASSERT_LESS_THAN_INT(
		 "test_number",
		 test_number,
		 1000 );
	}
	/* Test libwrc_stream_open with a memory function failing
	 */
	for( test_number = 0;
	     test_number < 100;
	     test_number++ )
	{
		result = libwrc_stream_initialize(
		          &stream,
		          NULL );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		wrc_test_malloc_attempts_before_fail = test_number;

		result = libwrc_stream_open(
		          stream,
		          "wrc_test_stream_missing_file",
		          LIBWRC_OPEN_READ,
		          NULL );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		wrc_test_stream_free_memory_data(
		 &stream,
		 &file_io_handle );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			break;
		}
	}
	WRC_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 100 );

	return( 1 );

on_error:
	wrc_test_malloc_attempts_before_fail = -1;
	wrc_test_memcpy_attempts_before_fail = -1;
	wrc_test_memset_attempts_before_fail = -1;

	wrc_test_stream_free_memory_data(
	 &stream,
	 &file_io_handle );

	return( 0 );
}

#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

/* Tests the libwrc_stream_open functions with invalid arguments and closing an incomplete stream
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_open_close_failures(
     void )
{
	libbfio_handle_t *file_io_handle  = NULL;
	libcerror_error_t *error          = NULL;
	libwrc_io_handle_t *io_handle     = NULL;
	libwrc_stream_t *stream           = NULL;
	int result                        = 0;

	/* Initialize test
	 */
	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          wrc_test_stream_data2,
	          88,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libwrc_stream_open(
	          stream,
	          "wrc_test_stream_missing_file",
	          0,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open(
	          stream,
	          "wrc_test_stream_missing_file",
	          LIBWRC_ACCESS_FLAG_WRITE,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          NULL,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          0,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_ACCESS_FLAG_WRITE,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* A pending abort is cleared when the stream is opened
	 */
	result = libwrc_stream_signal_abort(
	          stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "abort",
	 ( (libwrc_internal_stream_t *) stream )->io_handle->abort,
	 0 );

	/* Closing a stream without an IO handle
	 */
	io_handle                                          = ( (libwrc_internal_stream_t *) stream )->io_handle;
	( (libwrc_internal_stream_t *) stream )->io_handle = NULL;

	result = libwrc_stream_close(
	          stream,
	          &error );

	( (libwrc_internal_stream_t *) stream )->io_handle = io_handle;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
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
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Frees an IO handle but returns an error
 * Returns -1
 */
int wrc_test_stream_failing_io_free(
     intptr_t **io_handle,
     libcerror_error_t **error WRC_TEST_ATTRIBUTE_UNUSED )
{
	WRC_TEST_UNREFERENCED_PARAMETER( error )

	*io_handle = NULL;

	return( -1 );
}

/* Fails to open an IO handle
 * Returns -1
 */
int wrc_test_stream_failing_io_open(
     intptr_t *io_handle WRC_TEST_ATTRIBUTE_UNUSED,
     int access_flags WRC_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error WRC_TEST_ATTRIBUTE_UNUSED )
{
	WRC_TEST_UNREFERENCED_PARAMETER( io_handle )
	WRC_TEST_UNREFERENCED_PARAMETER( access_flags )
	WRC_TEST_UNREFERENCED_PARAMETER( error )

	return( -1 );
}

/* Fails to close an IO handle
 * Returns -1
 */
int wrc_test_stream_failing_io_close(
     intptr_t *io_handle WRC_TEST_ATTRIBUTE_UNUSED,
     libcerror_error_t **error WRC_TEST_ATTRIBUTE_UNUSED )
{
	WRC_TEST_UNREFERENCED_PARAMETER( io_handle )
	WRC_TEST_UNREFERENCED_PARAMETER( error )

	return( -1 );
}

/* Determines if an IO handle is open
 * The IO handle is an int that contains the value to return
 */
int wrc_test_stream_failing_io_is_open(
     intptr_t *io_handle,
     libcerror_error_t **error WRC_TEST_ATTRIBUTE_UNUSED )
{
	WRC_TEST_UNREFERENCED_PARAMETER( error )

	return( *( (int *) io_handle ) );
}

/* Tests the libwrc_stream functions with a file IO handle that fails
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_failing_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle          = NULL;
	libcerror_error_t *error                  = NULL;
	libwrc_internal_stream_t *internal_stream = NULL;
	libwrc_stream_t *stream                   = NULL;
	int is_open                               = -1;
	int result                                = 0;

	/* Initialize test
	 */
	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &is_open,
	          &wrc_test_stream_failing_io_free,
	          NULL,
	          &wrc_test_stream_failing_io_open,
	          &wrc_test_stream_failing_io_close,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          &wrc_test_stream_failing_io_is_open,
	          NULL,
	          LIBBFIO_FLAG_IO_HANDLE_MANAGED,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libwrc_stream_initialize(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The file IO handle fails to determine if it is open
	 */
	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The file IO handle fails to open
	 */
	is_open = 0;

	result = libwrc_stream_open_file_io_handle(
	          stream,
	          file_io_handle,
	          LIBWRC_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The file IO handle fails to free
	 */
	internal_stream = (libwrc_internal_stream_t *) stream;

	internal_stream->file_io_handle                    = file_io_handle;
	internal_stream->file_io_handle_created_in_library = 1;
	file_io_handle                                     = NULL;

	result = libwrc_stream_close(
	          stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* The file IO handle fails to close when the stream is freed
	 */
	result = libbfio_handle_initialize(
	          &file_io_handle,
	          (intptr_t *) &is_open,
	          NULL,
	          NULL,
	          NULL,
	          &wrc_test_stream_failing_io_close,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          LIBBFIO_FLAG_IO_HANDLE_NON_MANAGED,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_stream->file_io_handle                   = file_io_handle;
	internal_stream->file_io_handle_opened_in_library = 1;

	result = libwrc_stream_free(
	          &stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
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
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libwrc_stream functions with an incomplete or damaged stream
 * Returns 1 if successful or 0 if not
 */
int wrc_test_stream_damaged_state(
     void )
{
#if defined( HAVE_WRC_TEST_MEMORY )
	uint16_t utf16_mui_name[ 4 ] = { 'M', 'U', 'I', 0 };
#endif
	uint16_t utf16_name[ 5 ]     = { 't', 'e', 's', 't', 0 };

	libbfio_handle_t *file_io_handle                  = NULL;
	libcdata_tree_node_t *root_node                   = NULL;
	libcdata_tree_node_t *sub_node                    = NULL;
	libcerror_error_t *error                          = NULL;
	libwrc_internal_stream_t *internal_stream         = NULL;
	libwrc_io_handle_t *io_handle                     = NULL;
	libwrc_resource_node_entry_t *detached_entry      = NULL;
	libwrc_resource_node_entry_t *resource_node_entry = NULL;
	libwrc_resource_t *resource                       = NULL;
	libwrc_stream_t *stream                           = NULL;
	size_t name_string_size                           = 0;
	int codepage                                      = 0;
	int number_of_sub_nodes                           = 0;
	int result                                        = 0;
	int sub_node_index                                = 0;

	/* Initialize test
	 */
	result = wrc_test_stream_open_memory_data(
	          &stream,
	          &file_io_handle,
	          wrc_test_stream_data1,
	          322,
	          0x1000 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_stream = (libwrc_internal_stream_t *) stream;

	/* Missing IO handle
	 */
	io_handle                  = internal_stream->io_handle;
	internal_stream->io_handle = NULL;

	result = libwrc_stream_signal_abort(
	          stream,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_ascii_codepage(
	          stream,
	          &codepage,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_set_ascii_codepage(
	          stream,
	          LIBWRC_CODEPAGE_WINDOWS_1252,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_internal_stream_open_read(
	          internal_stream,
	          file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_stream->io_handle = io_handle;
	io_handle                  = NULL;

	/* Missing resources root node
	 */
	root_node                            = internal_stream->resources_root_node;
	internal_stream->resources_root_node = NULL;

	result = libwrc_stream_get_resource_by_identifier(
	          stream,
	          1,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_stream_get_resource_by_type(
	          stream,
	          1,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_utf8_name(
	          stream,
	          (uint8_t *) "test",
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_utf16_name(
	          stream,
	          utf16_name,
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	internal_stream->resources_root_node = root_node;
	root_node                            = NULL;

	/* Sub nodes without a resource node entry
	 */
	result = libcdata_tree_node_get_sub_node_by_index(
	          internal_stream->resources_root_node,
	          0,
	          &sub_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_get_value(
	          sub_node,
	          (intptr_t **) &resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          sub_node,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	detached_entry = resource_node_entry;

	result = libwrc_stream_get_resource_by_identifier(
	          stream,
	          1,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_type(
	          stream,
	          1,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_utf8_name(
	          stream,
	          (uint8_t *) "test",
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_utf16_name(
	          stream,
	          utf16_name,
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcdata_tree_node_set_value(
	          sub_node,
	          (intptr_t *) resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	detached_entry = NULL;

	/* Names with an odd number of bytes
	 */
	result = libcdata_tree_node_get_number_of_sub_nodes(
	          internal_stream->resources_root_node,
	          &number_of_sub_nodes,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	for( sub_node_index = 0;
	     sub_node_index < number_of_sub_nodes;
	     sub_node_index++ )
	{
		result = libcdata_tree_node_get_sub_node_by_index(
		          internal_stream->resources_root_node,
		          sub_node_index,
		          &sub_node,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libcdata_tree_node_get_value(
		          sub_node,
		          (intptr_t **) &resource_node_entry,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( resource_node_entry->name_string != NULL )
		{
			name_string_size                      = resource_node_entry->name_string_size;
			resource_node_entry->name_string_size = 1;

			break;
		}
	}
	WRC_TEST_ASSERT_LESS_THAN_INT(
	 "sub_node_index",
	 sub_node_index,
	 number_of_sub_nodes );

	result = libwrc_stream_get_resource_by_utf8_name(
	          stream,
	          (uint8_t *) "test",
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libwrc_stream_get_resource_by_utf16_name(
	          stream,
	          utf16_name,
	          4,
	          &resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	resource_node_entry->name_string_size = name_string_size;

#if defined( HAVE_WRC_TEST_MEMORY )

	/* The resource cannot be created
	 */
	wrc_test_malloc_attempts_before_fail = 0;

	result = libwrc_stream_get_resource_by_identifier(
	          stream,
	          1,
	          &resource,
	          &error );

	if( wrc_test_malloc_attempts_before_fail != -1 )
	{
		wrc_test_malloc_attempts_before_fail = -1;

		libwrc_resource_free(
		 &resource,
		 NULL );
	}
	else
	{
		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	wrc_test_malloc_attempts_before_fail = 0;

	result = libwrc_stream_get_resource_by_type(
	          stream,
	          1,
	          &resource,
	          &error );

	if( wrc_test_malloc_attempts_before_fail != -1 )
	{
		wrc_test_malloc_attempts_before_fail = -1;

		libwrc_resource_free(
		 &resource,
		 NULL );
	}
	else
	{
		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	wrc_test_malloc_attempts_before_fail = 0;

	result = libwrc_stream_get_resource_by_utf8_name(
	          stream,
	          (uint8_t *) "MUI",
	          3,
	          &resource,
	          &error );

	if( wrc_test_malloc_attempts_before_fail != -1 )
	{
		wrc_test_malloc_attempts_before_fail = -1;

		libwrc_resource_free(
		 &resource,
		 NULL );
	}
	else
	{
		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
	wrc_test_malloc_attempts_before_fail = 0;

	result = libwrc_stream_get_resource_by_utf16_name(
	          stream,
	          utf16_mui_name,
	          3,
	          &resource,
	          &error );

	if( wrc_test_malloc_attempts_before_fail != -1 )
	{
		wrc_test_malloc_attempts_before_fail = -1;

		libwrc_resource_free(
		 &resource,
		 NULL );
	}
	else
	{
		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );

		WRC_TEST_ASSERT_IS_NULL(
		 "resource",
		 resource );
	}
#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

	wrc_test_stream_free_memory_data(
	 &stream,
	 &file_io_handle );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	/* Restore what was detached from the stream so that it is freed
	 */
	if( io_handle != NULL )
	{
		internal_stream->io_handle = io_handle;
	}
	if( root_node != NULL )
	{
		internal_stream->resources_root_node = root_node;
	}
	if( detached_entry != NULL )
	{
		libcdata_tree_node_set_value(
		 sub_node,
		 (intptr_t *) detached_entry,
		 NULL );
	}
	wrc_test_stream_free_memory_data(
	 &stream,
	 &file_io_handle );

	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc,
     wchar_t * const argv[] )
#else
int main(
     int argc,
     char * const argv[] )
#endif
{
	FILE *file_stream                          = NULL;
	libbfio_handle_t *file_io_handle           = NULL;
	libcerror_error_t *error                   = NULL;
	libwrc_stream_t *stream                    = NULL;
	system_character_t *option_virtual_address = NULL;
	system_character_t *source                 = NULL;
	system_integer_t option                    = 0;
	size_t string_length                       = 0;
	size_t write_count                         = 0;
	uint64_t virtual_address                   = 0;
	int result                                 = 0;

	while( ( option = wrc_test_getopt(
	                   argc,
	                   argv,
	                   _SYSTEM_STRING( "v:" ) ) ) != (system_integer_t) -1 )
	{
		switch( option )
		{
			case (system_integer_t) '?':
			default:
				fprintf(
				 stderr,
				 "Invalid argument: %" PRIs_SYSTEM ".\n",
				 argv[ optind - 1 ] );

				return( EXIT_FAILURE );

			case (system_integer_t) 'v':
				option_virtual_address = optarg;

				break;
		}
	}
	if( optind < argc )
	{
		source = argv[ optind ];
	}
	if( option_virtual_address != NULL )
	{
		string_length = system_string_length(
		                 option_virtual_address );

		result = wrc_test_system_string_copy_from_64_bit_in_decimal(
		          option_virtual_address,
		          string_length + 1,
		          (uint64_t *) &virtual_address,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#if defined( HAVE_DEBUG_OUTPUT ) && defined( WRC_TEST_STREAM_VERBOSE )
	libwrc_notify_set_verbose(
	 1 );
	libwrc_notify_set_stream(
	 stderr,
	 NULL );
#endif

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

	WRC_TEST_RUN(
	 "libwrc_stream_open_damaged_data",
	 wrc_test_stream_open_damaged_data );

	WRC_TEST_RUN(
	 "libwrc_stream_failing_file_io_handle",
	 wrc_test_stream_failing_file_io_handle );

	WRC_TEST_RUN(
	 "libwrc_stream_open_close_failures",
	 wrc_test_stream_open_close_failures );

	WRC_TEST_RUN(
	 "libwrc_stream_damaged_state",
	 wrc_test_stream_damaged_state );

#if defined( HAVE_WRC_TEST_MEMORY )

	WRC_TEST_RUN(
	 "libwrc_stream_open_memory_failures",
	 wrc_test_stream_open_memory_failures );

#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

	WRC_TEST_RUN(
	 "libwrc_stream_initialize",
	 wrc_test_stream_initialize );

	WRC_TEST_RUN(
	 "libwrc_stream_free",
	 wrc_test_stream_free );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )
	if( source != NULL )
	{
		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_open",
		 wrc_test_stream_open,
		 source,
		 (uint32_t) virtual_address );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_open_wide",
		 wrc_test_stream_open_wide,
		 source,
		 (uint32_t) virtual_address );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_open_file_io_handle",
		 wrc_test_stream_open_file_io_handle,
		 source,
		 (uint32_t) virtual_address );

		WRC_TEST_RUN(
		 "libwrc_stream_close",
		 wrc_test_stream_close );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_open_close",
		 wrc_test_stream_open_close,
		 source,
		 (uint32_t) virtual_address );

		/* Initialize test
		 */
		result = libbfio_file_initialize(
		          &file_io_handle,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		string_length = system_string_length(
		                 source );

#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
		result = libbfio_file_set_name_wide(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#else
		result = libbfio_file_set_name(
		          file_io_handle,
		          source,
		          string_length,
		          &error );
#endif
		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = wrc_test_stream_open_source(
		          &stream,
		          file_io_handle,
		          (uint32_t) virtual_address,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "stream",
		 stream );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_signal_abort",
		 wrc_test_stream_signal_abort,
		 stream );

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

		/* TODO: add tests for libwrc_stream_open_read
		 */

#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_ascii_codepage",
		 wrc_test_stream_get_ascii_codepage,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_set_ascii_codepage",
		 wrc_test_stream_set_ascii_codepage,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_virtual_address",
		 wrc_test_stream_get_virtual_address,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_set_virtual_address",
		 wrc_test_stream_set_virtual_address,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_number_of_resources",
		 wrc_test_stream_get_number_of_resources,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_index",
		 wrc_test_stream_get_resource_by_index,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_identifier",
		 wrc_test_stream_get_resource_by_identifier,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_type",
		 wrc_test_stream_get_resource_by_type,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_utf8_name",
		 wrc_test_stream_get_resource_by_utf8_name,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_utf16_name",
		 wrc_test_stream_get_resource_by_utf16_name,
		 stream );

		/* Clean up
		 */
		result = wrc_test_stream_close_source(
		          &stream,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		WRC_TEST_ASSERT_IS_NULL(
		 "stream",
		 stream );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	else
	{
		/* Write synthetic stream data to a temporary file for open/close tests
		 */
		file_stream = file_stream_open(
		               "wrc_test_stream.rsrc",
		               FILE_STREAM_BINARY_OPEN_WRITE );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "file_stream",
		 file_stream );

		write_count = file_stream_write(
		               file_stream,
		               wrc_test_stream_data1,
		               sizeof( wrc_test_stream_data1 ) );

		WRC_TEST_ASSERT_EQUAL_SIZE(
		 "write_count",
		 write_count,
		 sizeof( wrc_test_stream_data1 ) );

		result = file_stream_close(
		          file_stream );

		file_stream = NULL;

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_open",
		 wrc_test_stream_open,
		 _SYSTEM_STRING( "wrc_test_stream.rsrc" ),
		 (uint32_t) 0x00001000UL );

#if defined( HAVE_WIDE_CHARACTER_TYPE )

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_open_wide",
		 wrc_test_stream_open_wide,
		 _SYSTEM_STRING( "wrc_test_stream.rsrc" ),
		 (uint32_t) 0x00001000UL );

#endif /* defined( HAVE_WIDE_CHARACTER_TYPE ) */

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_open_file_io_handle",
		 wrc_test_stream_open_file_io_handle,
		 _SYSTEM_STRING( "wrc_test_stream.rsrc" ),
		 (uint32_t) 0x00001000UL );

		WRC_TEST_RUN(
		 "libwrc_stream_close",
		 wrc_test_stream_close );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_open_close",
		 wrc_test_stream_open_close,
		 _SYSTEM_STRING( "wrc_test_stream.rsrc" ),
		 (uint32_t) 0x00001000UL );

		remove(
		 "wrc_test_stream.rsrc" );

		WRC_TEST_RUN(
		 "libwrc_stream_open_file_io_handle",
		 wrc_test_stream_open_file_io_handle_memory );

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

		WRC_TEST_RUN(
		 "libwrc_internal_stream_open_read",
		 wrc_test_stream_open_read );

#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

		/* Initialize in-memory stream test
		 */
		result = libbfio_memory_range_initialize(
		          &file_io_handle,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "file_io_handle",
		 file_io_handle );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_memory_range_set(
		          file_io_handle,
		          wrc_test_stream_data1,
		          322,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = wrc_test_stream_open_source(
		          &stream,
		          file_io_handle,
		          0x00001000UL,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "stream",
		 stream );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_signal_abort",
		 wrc_test_stream_signal_abort,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_ascii_codepage",
		 wrc_test_stream_get_ascii_codepage,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_set_ascii_codepage",
		 wrc_test_stream_set_ascii_codepage,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_virtual_address",
		 wrc_test_stream_get_virtual_address,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_set_virtual_address",
		 wrc_test_stream_set_virtual_address,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_number_of_resources",
		 wrc_test_stream_get_number_of_resources,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_index",
		 wrc_test_stream_get_resource_by_index,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_identifier",
		 wrc_test_stream_get_resource_by_identifier,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_type",
		 wrc_test_stream_get_resource_by_type,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_utf8_name",
		 wrc_test_stream_get_resource_by_utf8_name,
		 stream );

		WRC_TEST_RUN_WITH_ARGS(
		 "libwrc_stream_get_resource_by_utf16_name",
		 wrc_test_stream_get_resource_by_utf16_name,
		 stream );

		/* Clean up
		 */
		result = wrc_test_stream_close_source(
		          &stream,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		WRC_TEST_ASSERT_IS_NULL(
		 "stream",
		 stream );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libbfio_handle_free(
		          &file_io_handle,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "file_io_handle",
		 file_io_handle );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_SUCCESS );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "wrc_test_stream.rsrc" );

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( stream != NULL )
	{
		libwrc_stream_free(
		 &stream,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( EXIT_FAILURE );
}

