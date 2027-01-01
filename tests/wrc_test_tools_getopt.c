/*
 * Tools getopt functions test program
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

#include "wrc_test_macros.h"
#include "wrc_test_unused.h"

#include "../wrctools/wrctools_getopt.h"

/* The test options used by the tests
 */
static const wrctools_option_t wrc_test_tools_getopt_options[] =
{
	{ 'c', "codepage", "The ASCII codepage" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source file" },
	{ 'v', NULL, NULL }
};

static const wrctools_option_t wrc_test_tools_getopt_long_arguments[] =
{
	{ 0, "very_long_source_argument_name_number_one", "First source" },
	{ 0, "very_long_source_argument_name_number_two", "Second source" }
};

static const wrctools_option_t wrc_test_tools_getopt_long_options[] =
{
	{ 'a', "very_long_option_argument_name_one", "First long option" },
	{ 'b', "very_long_option_argument_name_two", "Second long option" },
	{ 'c', "very_long_option_argument_name_three", "Third long option" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source file" }
};

/* Tests the wrctools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];

	size_t options_string_length = 0;
	int compare_result           = 0;
	int result                   = 0;

	/* Test regular cases
	 */
	result = wrctools_getopt_get_options_string(
	          wrc_test_tools_getopt_options,
	          4,
	          options_string,
	          sizeof( options_string ) );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	WRC_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	compare_result = system_string_compare(
	                  options_string,
	                  _SYSTEM_STRING( "c:h" ),
	                  3 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	/* Test without options
	 */
	result = wrctools_getopt_get_options_string(
	          wrc_test_tools_getopt_options,
	          0,
	          options_string,
	          sizeof( options_string ) );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = wrctools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          sizeof( options_string ) );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wrctools_getopt_get_options_string(
	          wrc_test_tools_getopt_options,
	          4,
	          NULL,
	          sizeof( options_string ) );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wrctools_getopt_get_options_string(
	          wrc_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wrctools_getopt_get_options_string(
	          wrc_test_tools_getopt_options,
	          4,
	          options_string,
	          1 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = wrctools_getopt_get_options_string(
	          wrc_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the wrctools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream   = NULL;
	size_t iterator     = 0;
	size_t read_count   = 0;
	int compare_result  = 0;
	int number_of_lines = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	wrctools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	wrctools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	wrctools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping a text without indentation
	 */
	file_stream = file_stream_open(
	               "wrc_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wrctools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wrc_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	WRC_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	compare_result = narrow_string_compare(
	                  buffer,
	                  "The quick brown fox",
	                  19 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "compare_result",
	 compare_result,
	 0 );

	WRC_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 20 ]",
	 (uint8_t) buffer[ 20 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	WRC_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test wrapping a text with indentation
	 */
	file_stream = file_stream_open(
	               "wrc_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wrctools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wrc_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	WRC_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	WRC_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	WRC_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) ' ' );

	WRC_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) ' ' );

	WRC_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 22 ]",
	 (uint8_t) buffer[ 22 ],
	 (uint8_t) 'f' );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "wrc_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "wrc_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the wrctools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	wrctools_getopt_usage_fprint(
	 NULL,
	 "wrctest",
	 "Test description",
	 wrc_test_tools_getopt_options,
	 4 );

	wrctools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 wrc_test_tools_getopt_options,
	 4 );

	wrctools_getopt_usage_fprint(
	 stdout,
	 "wrctest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               "wrc_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wrctools_getopt_usage_fprint(
	 file_stream,
	 "wrctest",
	 "Test description",
	 wrc_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wrc_test_tools_getopt.log",
	               FILE_STREAM_OPEN_READ );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	WRC_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "Usage:",
	                 6 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "usage",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "codepage",
	                 8 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "codepage",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 "source",
	                 6 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test line wrapping with long options
	 */
	file_stream = file_stream_open(
	               "wrc_test_tools_getopt.log",
	               FILE_STREAM_OPEN_WRITE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wrctools_getopt_usage_fprint(
	 file_stream,
	 "wrctest",
	 NULL,
	 wrc_test_tools_getopt_long_options,
	 5 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "wrc_test_tools_getopt.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "wrc_test_tools_getopt.log" );

	return( 0 );
}

/* Tests the wrctools_getopt_usage_fprint function with long arguments
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_getopt_usage_fprint_long_arguments(
     void )
{
	char buffer[ 512 ];

	FILE *file_stream   = NULL;
	char *search_result = NULL;
	size_t read_count   = 0;
	int result          = 0;

	file_stream = file_stream_open(
	               "wrc_test_tools_getopt_arguments.log",
	               FILE_STREAM_OPEN_WRITE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	wrctools_getopt_usage_fprint(
	 file_stream,
	 "wrctest",
	 NULL,
	 wrc_test_tools_getopt_long_arguments,
	 2 );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = file_stream_open(
	               "wrc_test_tools_getopt_arguments.log",
	               FILE_STREAM_OPEN_READ );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) - 1 );

	WRC_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	buffer[ read_count ] = 0;

	/* Both arguments are printed in full
	 */
	search_result = narrow_string_search_string(
	                 buffer,
	                 " very_long_source_argument_name_number_one",
	                 42 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	search_result = narrow_string_search_string(
	                 buffer,
	                 " very_long_source_argument_name_number_two",
	                 42 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "search_result",
	 search_result );

	result = file_stream_close(
	          file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	remove(
	 "wrc_test_tools_getopt_arguments.log" );

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	remove(
	 "wrc_test_tools_getopt_arguments.log" );

	return( 0 );
}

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

	WRC_TEST_RUN(
	 "wrctools_getopt_get_options_string",
	 wrc_test_tools_getopt_get_options_string );

	WRC_TEST_RUN(
	 "wrctools_getopt_wrapped_fprint",
	 wrc_test_tools_getopt_wrapped_fprint );

	WRC_TEST_RUN(
	 "wrctools_getopt_usage_fprint",
	 wrc_test_tools_getopt_usage_fprint );

	WRC_TEST_RUN(
	 "wrctools_getopt_usage_fprint_long_arguments",
	 wrc_test_tools_getopt_usage_fprint_long_arguments );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
