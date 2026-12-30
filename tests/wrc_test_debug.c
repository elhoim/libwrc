/*
 * Library debug functions test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "wrc_test_functions.h"
#include "wrc_test_libbfio.h"
#include "wrc_test_libcerror.h"
#include "wrc_test_libwrc.h"
#include "wrc_test_macros.h"
#include "wrc_test_memory.h"
#include "wrc_test_unused.h"

#include "../libwrc/libwrc_debug.h"
#include "../libwrc/libwrc_definitions.h"

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libwrc_debug_get_resource_identifier function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_debug_get_resource_identifier(
     void )
{
	const char *string = NULL;
	int result         = 0;

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_CURSOR );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Cursor",
	          6 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_BITMAP );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_ICON );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_MENU );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_DIALOG );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_STRING_TABLE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_FONT_DIRECTORY );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_FONT );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_ACCELERATOR );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_RAW_DATA );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_MESSAGE_TABLE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_GROUP_CURSOR );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_GROUP_ICON );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_VERSION_INFORMATION );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_DIALOG_INCLUDE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_PLUG_AND_PLAY );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_VXD );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_ANIMATED_CURSOR );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_ANIMATED_ICON );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_HTML );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          LIBWRC_RESOURCE_IDENTIFIER_MANIFEST );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	string = libwrc_debug_get_resource_identifier(
	          0xffffffffUL );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "UNKNOWN",
	          7 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libwrc_debug_print_utf16_string_value function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_debug_print_utf16_string_value(
     void )
{
	uint8_t byte_stream[ 8 ] = { 't', 0, 'e', 0, 's', 0, 't', 0 };

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_debug_print_utf16_string_value(
	          "wrc_test_debug_print_utf16_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBWRC_ENDIAN_LITTLE,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_debug_print_utf16_string_value(
	          "wrc_test_debug_print_utf16_string_value",
	          "name",
	          NULL,
	          0,
	          LIBWRC_ENDIAN_LITTLE,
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
	result = libwrc_debug_print_utf16_string_value(
	          "wrc_test_debug_print_utf16_string_value",
	          "name",
	          byte_stream,
	          8,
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

#if defined( HAVE_WRC_TEST_MEMORY )

	/* Test libwrc_debug_print_utf16_string_value with malloc failing
	 */
	wrc_test_malloc_attempts_before_fail = 0;

	result = libwrc_debug_print_utf16_string_value(
	          "wrc_test_debug_print_utf16_string_value",
	          "name",
	          byte_stream,
	          8,
	          LIBWRC_ENDIAN_LITTLE,
	          &error );

	if( wrc_test_malloc_attempts_before_fail != -1 )
	{
		wrc_test_malloc_attempts_before_fail = -1;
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
	}
#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libwrc_debug_print_read_offsets function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_debug_print_read_offsets(
     void )
{
	uint8_t data[ 16 ] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15 };
	uint8_t buffer[ 8 ];

	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	ssize_t read_count               = 0;
	int result                       = 0;

	/* Initialize test with offset tracking enabled
	 */
	result = wrc_test_open_file_io_handle(
	          &file_io_handle,
	          data,
	          16,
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

	result = libbfio_handle_set_track_offsets_read(
	          file_io_handle,
	          1,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	read_count = libbfio_handle_read_buffer_at_offset(
	              file_io_handle,
	              buffer,
	              8,
	              0,
	              &error );

	WRC_TEST_ASSERT_EQUAL_SSIZE(
	 "read_count",
	 read_count,
	 (ssize_t) 8 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular case
	 */
	result = libwrc_debug_print_read_offsets(
	          file_io_handle,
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
	result = libwrc_debug_print_read_offsets(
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

	/* Clean up
	 */
	result = wrc_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc WRC_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] WRC_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc WRC_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] WRC_TEST_ATTRIBUTE_UNUSED )
#endif
{
	WRC_TEST_UNREFERENCED_PARAMETER( argc )
	WRC_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

	WRC_TEST_RUN(
	 "libwrc_debug_get_resource_identifier",
	 wrc_test_debug_get_resource_identifier );

	WRC_TEST_RUN(
	 "libwrc_debug_print_utf16_string_value",
	 wrc_test_debug_print_utf16_string_value );

	WRC_TEST_RUN(
	 "libwrc_debug_print_read_offsets",
	 wrc_test_debug_print_read_offsets );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */
}
