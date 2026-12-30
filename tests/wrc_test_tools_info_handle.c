/*
 * Tools info_handle type test program
 *
 * Copyright (C) 2014-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "wrc_test_libcerror.h"
#include "wrc_test_libwrc.h"
#include "wrc_test_macros.h"
#include "wrc_test_memory.h"
#include "wrc_test_unused.h"

#include "../wrctools/info_handle.h"

static const uint8_t wrc_test_tools_info_handle_manifest_data[ 381 ] = {
	0x3c, 0x3f, 0x78, 0x6d, 0x6c, 0x20, 0x76, 0x65, 0x72, 0x73, 0x69, 0x6f, 0x6e, 0x3d, 0x27, 0x31,
	0x2e, 0x30, 0x27, 0x20, 0x65, 0x6e, 0x63, 0x6f, 0x64, 0x69, 0x6e, 0x67, 0x3d, 0x27, 0x55, 0x54,
	0x46, 0x2d, 0x38, 0x27, 0x20, 0x73, 0x74, 0x61, 0x6e, 0x64, 0x61, 0x6c, 0x6f, 0x6e, 0x65, 0x3d,
	0x27, 0x79, 0x65, 0x73, 0x27, 0x3f, 0x3e, 0x0d, 0x0a, 0x3c, 0x61, 0x73, 0x73, 0x65, 0x6d, 0x62,
	0x6c, 0x79, 0x20, 0x78, 0x6d, 0x6c, 0x6e, 0x73, 0x3d, 0x27, 0x75, 0x72, 0x6e, 0x3a, 0x73, 0x63,
	0x68, 0x65, 0x6d, 0x61, 0x73, 0x2d, 0x6d, 0x69, 0x63, 0x72, 0x6f, 0x73, 0x6f, 0x66, 0x74, 0x2d,
	0x63, 0x6f, 0x6d, 0x3a, 0x61, 0x73, 0x6d, 0x2e, 0x76, 0x31, 0x27, 0x20, 0x6d, 0x61, 0x6e, 0x69,
	0x66, 0x65, 0x73, 0x74, 0x56, 0x65, 0x72, 0x73, 0x69, 0x6f, 0x6e, 0x3d, 0x27, 0x31, 0x2e, 0x30,
	0x27, 0x3e, 0x0d, 0x0a, 0x20, 0x20, 0x3c, 0x74, 0x72, 0x75, 0x73, 0x74, 0x49, 0x6e, 0x66, 0x6f,
	0x20, 0x78, 0x6d, 0x6c, 0x6e, 0x73, 0x3d, 0x22, 0x75, 0x72, 0x6e, 0x3a, 0x73, 0x63, 0x68, 0x65,
	0x6d, 0x61, 0x73, 0x2d, 0x6d, 0x69, 0x63, 0x72, 0x6f, 0x73, 0x6f, 0x66, 0x74, 0x2d, 0x63, 0x6f,
	0x6d, 0x3a, 0x61, 0x73, 0x6d, 0x2e, 0x76, 0x33, 0x22, 0x3e, 0x0d, 0x0a, 0x20, 0x20, 0x20, 0x20,
	0x3c, 0x73, 0x65, 0x63, 0x75, 0x72, 0x69, 0x74, 0x79, 0x3e, 0x0d, 0x0a, 0x20, 0x20, 0x20, 0x20,
	0x20, 0x20, 0x3c, 0x72, 0x65, 0x71, 0x75, 0x65, 0x73, 0x74, 0x65, 0x64, 0x50, 0x72, 0x69, 0x76,
	0x69, 0x6c, 0x65, 0x67, 0x65, 0x73, 0x3e, 0x0d, 0x0a, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20,
	0x20, 0x3c, 0x72, 0x65, 0x71, 0x75, 0x65, 0x73, 0x74, 0x65, 0x64, 0x45, 0x78, 0x65, 0x63, 0x75,
	0x74, 0x69, 0x6f, 0x6e, 0x4c, 0x65, 0x76, 0x65, 0x6c, 0x20, 0x6c, 0x65, 0x76, 0x65, 0x6c, 0x3d,
	0x27, 0x61, 0x73, 0x49, 0x6e, 0x76, 0x6f, 0x6b, 0x65, 0x72, 0x27, 0x20, 0x75, 0x69, 0x41, 0x63,
	0x63, 0x65, 0x73, 0x73, 0x3d, 0x27, 0x66, 0x61, 0x6c, 0x73, 0x65, 0x27, 0x20, 0x2f, 0x3e, 0x0d,
	0x0a, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x3c, 0x2f, 0x72, 0x65, 0x71, 0x75, 0x65, 0x73, 0x74,
	0x65, 0x64, 0x50, 0x72, 0x69, 0x76, 0x69, 0x6c, 0x65, 0x67, 0x65, 0x73, 0x3e, 0x0d, 0x0a, 0x20,
	0x20, 0x20, 0x20, 0x3c, 0x2f, 0x73, 0x65, 0x63, 0x75, 0x72, 0x69, 0x74, 0x79, 0x3e, 0x0d, 0x0a,
	0x20, 0x20, 0x3c, 0x2f, 0x74, 0x72, 0x75, 0x73, 0x74, 0x49, 0x6e, 0x66, 0x6f, 0x3e, 0x0d, 0x0a,
	0x3c, 0x2f, 0x61, 0x73, 0x73, 0x65, 0x6d, 0x62, 0x6c, 0x79, 0x3e, 0x0d, 0x0a };

static const uint8_t wrc_test_tools_info_handle_message_table_data[ 120 ] = {
	0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00,
	0xe8, 0x03, 0x00, 0x00, 0xe8, 0x03, 0x00, 0x00, 0x54, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
	0x43, 0x61, 0x74, 0x65, 0x67, 0x6f, 0x72, 0x79, 0x0d, 0x0a, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00,
	0x4d, 0x79, 0x20, 0x6d, 0x65, 0x73, 0x73, 0x61, 0x67, 0x65, 0x20, 0x77, 0x69, 0x74, 0x68, 0x20,
	0x70, 0x61, 0x72, 0x61, 0x6d, 0x65, 0x74, 0x65, 0x72, 0x73, 0x20, 0x25, 0x31, 0x20, 0x25, 0x32,
	0x2e, 0x0d, 0x0a, 0x00, 0x24, 0x00, 0x00, 0x00, 0x4d, 0x79, 0x20, 0x6d, 0x65, 0x73, 0x73, 0x61,
	0x67, 0x65, 0x20, 0x77, 0x69, 0x74, 0x68, 0x6f, 0x75, 0x74, 0x20, 0x70, 0x61, 0x72, 0x61, 0x6d,
	0x65, 0x74, 0x65, 0x72, 0x73, 0x0d, 0x0a, 0x00 };

static const uint8_t wrc_test_tools_info_handle_mui_data[ 232 ] = {
	0xcd, 0xfe, 0xcd, 0xfe, 0xe8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x11, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x9d, 0x73, 0x62, 0x3d,
	0x3f, 0x20, 0x93, 0x35, 0x58, 0xe7, 0x05, 0x7b, 0xb7, 0xf4, 0xd0, 0x03, 0xfb, 0xf0, 0xa9, 0x8b,
	0xbe, 0xdb, 0xf7, 0xb9, 0xb0, 0x39, 0x07, 0xe0, 0x06, 0xc4, 0x0e, 0xff, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x88, 0x00, 0x00, 0x00, 0x2a, 0x00, 0x00, 0x00, 0xb8, 0x00, 0x00, 0x00,
	0x08, 0x00, 0x00, 0x00, 0xc0, 0x00, 0x00, 0x00, 0x0e, 0x00, 0x00, 0x00, 0xd0, 0x00, 0x00, 0x00,
	0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xd8, 0x00, 0x00, 0x00,
	0x0c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x57, 0x00, 0x45, 0x00, 0x56, 0x00, 0x54, 0x00,
	0x5f, 0x00, 0x54, 0x00, 0x45, 0x00, 0x4d, 0x00, 0x50, 0x00, 0x4c, 0x00, 0x41, 0x00, 0x54, 0x00,
	0x45, 0x00, 0x00, 0x00, 0x4d, 0x00, 0x55, 0x00, 0x49, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x0b, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
	0x4d, 0x00, 0x55, 0x00, 0x49, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x0b, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00, 0x65, 0x00, 0x6e, 0x00, 0x2d, 0x00, 0x55, 0x00,
	0x53, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

static const uint8_t wrc_test_tools_info_handle_string_table_data[ 50 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x09, 0x00, 0x4d, 0x00, 0x79, 0x00, 0x20, 0x00, 0x73, 0x00, 0x74, 0x00, 0x72, 0x00, 0x69, 0x00,
	0x6e, 0x00, 0x67, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00 };

static const uint8_t wrc_test_tools_info_handle_version_information_data[ 764 ] = {
	0xfc, 0x02, 0x34, 0x00, 0x00, 0x00, 0x56, 0x00, 0x53, 0x00, 0x5f, 0x00, 0x56, 0x00, 0x45, 0x00,
	0x52, 0x00, 0x53, 0x00, 0x49, 0x00, 0x4f, 0x00, 0x4e, 0x00, 0x5f, 0x00, 0x49, 0x00, 0x4e, 0x00,
	0x46, 0x00, 0x4f, 0x00, 0x00, 0x00, 0x00, 0x00, 0xbd, 0x04, 0xef, 0xfe, 0x00, 0x00, 0x01, 0x00,
	0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x5c, 0x02, 0x00, 0x00,
	0x01, 0x00, 0x53, 0x00, 0x74, 0x00, 0x72, 0x00, 0x69, 0x00, 0x6e, 0x00, 0x67, 0x00, 0x46, 0x00,
	0x69, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x49, 0x00, 0x6e, 0x00, 0x66, 0x00, 0x6f, 0x00, 0x00, 0x00,
	0x38, 0x02, 0x00, 0x00, 0x01, 0x00, 0x30, 0x00, 0x34, 0x00, 0x30, 0x00, 0x39, 0x00, 0x30, 0x00,
	0x34, 0x00, 0x65, 0x00, 0x34, 0x00, 0x00, 0x00, 0x2a, 0x00, 0x09, 0x00, 0x01, 0x00, 0x43, 0x00,
	0x6f, 0x00, 0x6d, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x6e, 0x00, 0x74, 0x00, 0x73, 0x00, 0x00, 0x00,
	0x43, 0x00, 0x6f, 0x00, 0x6d, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x6e, 0x00, 0x74, 0x00, 0x73, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x5e, 0x00, 0x1b, 0x00, 0x01, 0x00, 0x46, 0x00, 0x69, 0x00, 0x6c, 0x00,
	0x65, 0x00, 0x44, 0x00, 0x65, 0x00, 0x73, 0x00, 0x63, 0x00, 0x72, 0x00, 0x69, 0x00, 0x70, 0x00,
	0x74, 0x00, 0x69, 0x00, 0x6f, 0x00, 0x6e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x57, 0x00, 0x69, 0x00,
	0x6e, 0x00, 0x64, 0x00, 0x6f, 0x00, 0x77, 0x00, 0x73, 0x00, 0x20, 0x00, 0x52, 0x00, 0x65, 0x00,
	0x73, 0x00, 0x6f, 0x00, 0x75, 0x00, 0x72, 0x00, 0x63, 0x00, 0x65, 0x00, 0x20, 0x00, 0x74, 0x00,
	0x65, 0x00, 0x73, 0x00, 0x74, 0x00, 0x20, 0x00, 0x66, 0x00, 0x69, 0x00, 0x6c, 0x00, 0x65, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x2c, 0x00, 0x06, 0x00, 0x01, 0x00, 0x46, 0x00, 0x69, 0x00, 0x6c, 0x00,
	0x65, 0x00, 0x56, 0x00, 0x65, 0x00, 0x72, 0x00, 0x73, 0x00, 0x69, 0x00, 0x6f, 0x00, 0x6e, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x31, 0x00, 0x2e, 0x00, 0x30, 0x00, 0x2e, 0x00, 0x30, 0x00, 0x00, 0x00,
	0x3a, 0x00, 0x0d, 0x00, 0x01, 0x00, 0x49, 0x00, 0x6e, 0x00, 0x74, 0x00, 0x65, 0x00, 0x72, 0x00,
	0x6e, 0x00, 0x61, 0x00, 0x6c, 0x00, 0x4e, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x00, 0x00,
	0x77, 0x00, 0x72, 0x00, 0x63, 0x00, 0x5f, 0x00, 0x74, 0x00, 0x65, 0x00, 0x73, 0x00, 0x74, 0x00,
	0x2e, 0x00, 0x64, 0x00, 0x6c, 0x00, 0x6c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x84, 0x00, 0x30, 0x00,
	0x01, 0x00, 0x4c, 0x00, 0x65, 0x00, 0x67, 0x00, 0x61, 0x00, 0x6c, 0x00, 0x43, 0x00, 0x6f, 0x00,
	0x70, 0x00, 0x79, 0x00, 0x72, 0x00, 0x69, 0x00, 0x67, 0x00, 0x68, 0x00, 0x74, 0x00, 0x00, 0x00,
	0x28, 0x00, 0x43, 0x00, 0x29, 0x00, 0x20, 0x00, 0x32, 0x00, 0x30, 0x00, 0x31, 0x00, 0x37, 0x00,
	0x2c, 0x00, 0x20, 0x00, 0x4a, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x63, 0x00, 0x68, 0x00, 0x69, 0x00,
	0x6d, 0x00, 0x20, 0x00, 0x4d, 0x00, 0x65, 0x00, 0x74, 0x00, 0x7a, 0x00, 0x20, 0x00, 0x3c, 0x00,
	0x6a, 0x00, 0x6f, 0x00, 0x61, 0x00, 0x63, 0x00, 0x68, 0x00, 0x69, 0x00, 0x6d, 0x00, 0x2e, 0x00,
	0x6d, 0x00, 0x65, 0x00, 0x74, 0x00, 0x7a, 0x00, 0x40, 0x00, 0x67, 0x00, 0x6d, 0x00, 0x61, 0x00,
	0x69, 0x00, 0x6c, 0x00, 0x2e, 0x00, 0x63, 0x00, 0x6f, 0x00, 0x6d, 0x00, 0x3e, 0x00, 0x00, 0x00,
	0x42, 0x00, 0x0d, 0x00, 0x01, 0x00, 0x4f, 0x00, 0x72, 0x00, 0x69, 0x00, 0x67, 0x00, 0x69, 0x00,
	0x6e, 0x00, 0x61, 0x00, 0x6c, 0x00, 0x46, 0x00, 0x69, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x6e, 0x00,
	0x61, 0x00, 0x6d, 0x00, 0x65, 0x00, 0x00, 0x00, 0x77, 0x00, 0x72, 0x00, 0x63, 0x00, 0x5f, 0x00,
	0x74, 0x00, 0x65, 0x00, 0x73, 0x00, 0x74, 0x00, 0x2e, 0x00, 0x64, 0x00, 0x6c, 0x00, 0x6c, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x32, 0x00, 0x09, 0x00, 0x01, 0x00, 0x50, 0x00, 0x72, 0x00, 0x6f, 0x00,
	0x64, 0x00, 0x75, 0x00, 0x63, 0x00, 0x74, 0x00, 0x4e, 0x00, 0x61, 0x00, 0x6d, 0x00, 0x65, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x77, 0x00, 0x72, 0x00, 0x63, 0x00, 0x5f, 0x00, 0x74, 0x00, 0x65, 0x00,
	0x73, 0x00, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00, 0x30, 0x00, 0x06, 0x00, 0x01, 0x00, 0x50, 0x00,
	0x72, 0x00, 0x6f, 0x00, 0x64, 0x00, 0x75, 0x00, 0x63, 0x00, 0x74, 0x00, 0x56, 0x00, 0x65, 0x00,
	0x72, 0x00, 0x73, 0x00, 0x69, 0x00, 0x6f, 0x00, 0x6e, 0x00, 0x00, 0x00, 0x31, 0x00, 0x2e, 0x00,
	0x30, 0x00, 0x2e, 0x00, 0x30, 0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0x01, 0x00, 0x56, 0x00,
	0x61, 0x00, 0x72, 0x00, 0x46, 0x00, 0x69, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x49, 0x00, 0x6e, 0x00,
	0x66, 0x00, 0x6f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x24, 0x00, 0x04, 0x00, 0x00, 0x00, 0x54, 0x00,
	0x72, 0x00, 0x61, 0x00, 0x6e, 0x00, 0x73, 0x00, 0x6c, 0x00, 0x61, 0x00, 0x74, 0x00, 0x69, 0x00,
	0x6f, 0x00, 0x6e, 0x00, 0x00, 0x00, 0x00, 0x00, 0x09, 0x04, 0xe4, 0x04 };

/* Writes a resource node header with 1 entry and its single entry
 */
static void wrc_test_tools_info_handle_write_single_node(
             uint8_t *buffer,
             size_t offset,
             uint16_t number_of_named_entries,
             uint16_t number_of_unnamed_entries,
             uint32_t entry_identifier,
             uint32_t entry_offset )
{
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ offset + 12 ] ),
	 number_of_named_entries );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ offset + 14 ] ),
	 number_of_unnamed_entries );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ offset + 16 ] ),
	 entry_identifier );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ offset + 20 ] ),
	 entry_offset );
}

/* Writes a resource data descriptor
 */
static void wrc_test_tools_info_handle_write_data_descriptor(
             uint8_t *buffer,
             size_t offset,
             uint32_t virtual_address,
             uint32_t data_size )
{
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ offset ] ),
	 virtual_address );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ offset + 4 ] ),
	 data_size );
}

/* Generates a synthetic .rsrc section buffer containing all resource types
 * Returns a pointer to the allocated buffer or NULL on error
 */
static uint8_t *wrc_test_tools_info_handle_generate_rsrc_data(
                 uint32_t virtual_address,
                 int corrupt_payloads,
                 size_t *rsrc_data_size )
{
	const uint32_t unnamed_identifiers[ 22 ] = {
		LIBWRC_RESOURCE_IDENTIFIER_CURSOR,
		LIBWRC_RESOURCE_IDENTIFIER_BITMAP,
		LIBWRC_RESOURCE_IDENTIFIER_ICON,
		LIBWRC_RESOURCE_IDENTIFIER_MENU,
		LIBWRC_RESOURCE_IDENTIFIER_DIALOG,
		LIBWRC_RESOURCE_IDENTIFIER_STRING_TABLE,
		LIBWRC_RESOURCE_IDENTIFIER_FONT_DIRECTORY,
		LIBWRC_RESOURCE_IDENTIFIER_FONT,
		LIBWRC_RESOURCE_IDENTIFIER_ACCELERATOR,
		LIBWRC_RESOURCE_IDENTIFIER_RAW_DATA,
		LIBWRC_RESOURCE_IDENTIFIER_MESSAGE_TABLE,
		LIBWRC_RESOURCE_IDENTIFIER_GROUP_CURSOR,
		LIBWRC_RESOURCE_IDENTIFIER_GROUP_ICON,
		LIBWRC_RESOURCE_IDENTIFIER_VERSION_INFORMATION,
		LIBWRC_RESOURCE_IDENTIFIER_DIALOG_INCLUDE,
		LIBWRC_RESOURCE_IDENTIFIER_PLUG_AND_PLAY,
		LIBWRC_RESOURCE_IDENTIFIER_VXD,
		LIBWRC_RESOURCE_IDENTIFIER_ANIMATED_CURSOR,
		LIBWRC_RESOURCE_IDENTIFIER_ANIMATED_ICON,
		LIBWRC_RESOURCE_IDENTIFIER_HTML,
		LIBWRC_RESOURCE_IDENTIFIER_MANIFEST,
		0x00000099UL
	};

	const uint8_t name_mui[ 8 ] = {
		0x03, 0x00, 'M', 0x00, 'U', 0x00, 'I', 0x00 };

	const uint8_t name_test[ 10 ] = {
		0x04, 0x00, 'T', 0x00, 'E', 0x00, 'S', 0x00, 'T', 0x00 };

	const uint8_t name_item[ 10 ] = {
		0x04, 0x00, 'I', 0x00, 'T', 0x00, 'E', 0x00, 'M', 0x00 };

	uint8_t *buffer    = NULL;
	size_t buffer_size = 0x08a0;
	size_t entry_pos   = 0;
	uint32_t sub_off   = 0;
	int entry_index    = 0;

	if( rsrc_data_size == NULL )
	{
		return( NULL );
	}
	buffer = (uint8_t *) memory_allocate(
	                      buffer_size );

	if( buffer == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     buffer,
	     0,
	     buffer_size ) == NULL )
	{
		memory_free(
		 buffer );

		return( NULL );
	}
	/* Level 1 (root) header at 0x0000: 2 named entries + 22 unnamed entries
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 12 ] ),
	 2 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 14 ] ),
	 22 );

	/* Named entry 0: "MUI" -> Level 2 at 0x00d0
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 16 ] ),
	 0x80000268UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 20 ] ),
	 0x800000d0UL );

	/* Named entry 1: "TEST" -> Level 2 at 0x00e8
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 24 ] ),
	 0x80000270UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 28 ] ),
	 0x800000e8UL );

	/* 22 unnamed entries starting at offset 32
	 */
	for( entry_index = 0;
	     entry_index < 22;
	     entry_index++ )
	{
		entry_pos = 32 + ( (size_t) entry_index * 8 );

		if( unnamed_identifiers[ entry_index ] == LIBWRC_RESOURCE_IDENTIFIER_STRING_TABLE )
		{
			sub_off = 0x80000118UL;
		}
		else if( unnamed_identifiers[ entry_index ] == LIBWRC_RESOURCE_IDENTIFIER_MESSAGE_TABLE )
		{
			sub_off = 0x80000130UL;
		}
		else if( unnamed_identifiers[ entry_index ] == LIBWRC_RESOURCE_IDENTIFIER_VERSION_INFORMATION )
		{
			sub_off = 0x80000148UL;
		}
		else if( unnamed_identifiers[ entry_index ] == LIBWRC_RESOURCE_IDENTIFIER_MANIFEST )
		{
			sub_off = 0x80000160UL;
		}
		else
		{
			sub_off = 0x80000100UL;
		}
		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ entry_pos ] ),
		 unnamed_identifiers[ entry_index ] );
		byte_stream_copy_from_uint32_little_endian(
		 &( buffer[ entry_pos + 4 ] ),
		 sub_off );
	}
	/* Level 2 nodes (0x00d0 .. 0x0177)
	 */
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x00d0,
	 0,
	 1,
	 1,
	 0x80000178UL );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x00e8,
	 1,
	 0,
	 0x8000027cUL,
	 0x80000190UL );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x0100,
	 0,
	 1,
	 1,
	 0x80000190UL );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x0118,
	 0,
	 1,
	 1,
	 0x800001a8UL );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x0130,
	 0,
	 1,
	 1,
	 0x800001c0UL );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x0148,
	 0,
	 1,
	 1,
	 0x800001d8UL );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x0160,
	 0,
	 1,
	 1,
	 0x800001f0UL );

	/* Level 3 nodes (0x0178 .. 0x0207): language 0x0409 -> data descriptors
	 */
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x0178,
	 0,
	 1,
	 0x0409,
	 0x0208 );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x0190,
	 0,
	 1,
	 0x0409,
	 0x0218 );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x01a8,
	 0,
	 1,
	 0x0409,
	 0x0228 );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x01c0,
	 0,
	 1,
	 0x0409,
	 0x0238 );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x01d8,
	 0,
	 1,
	 0x0409,
	 0x0248 );
	wrc_test_tools_info_handle_write_single_node(
	 buffer,
	 0x01f0,
	 0,
	 1,
	 0x0409,
	 0x0258 );

	/* Data descriptors (0x0208 .. 0x0267)
	 */
	wrc_test_tools_info_handle_write_data_descriptor(
	 buffer,
	 0x0208,
	 virtual_address + 0x028c,
	 ( corrupt_payloads == 2 ) ? 0 : ( ( corrupt_payloads != 0 ) ? 4 : 232 ) );
	wrc_test_tools_info_handle_write_data_descriptor(
	 buffer,
	 0x0218,
	 virtual_address + 0x0288,
	 4 );
	wrc_test_tools_info_handle_write_data_descriptor(
	 buffer,
	 0x0228,
	 virtual_address + 0x0374,
	 ( corrupt_payloads == 2 ) ? 0 : ( ( corrupt_payloads != 0 ) ? 1 : 50 ) );
	wrc_test_tools_info_handle_write_data_descriptor(
	 buffer,
	 0x0238,
	 virtual_address + 0x03a8,
	 ( corrupt_payloads == 2 ) ? 0 : ( ( corrupt_payloads != 0 ) ? 4 : 120 ) );
	wrc_test_tools_info_handle_write_data_descriptor(
	 buffer,
	 0x0248,
	 virtual_address + 0x0420,
	 ( corrupt_payloads == 2 ) ? 0 : ( ( corrupt_payloads != 0 ) ? 4 : 764 ) );
	wrc_test_tools_info_handle_write_data_descriptor(
	 buffer,
	 0x0258,
	 virtual_address + 0x071c,
	 ( corrupt_payloads != 0 ) ? 0 : 381 );

	/* UTF-16LE name strings
	 */
	if( memory_copy(
	     &( buffer[ 0x0268 ] ),
	     name_mui,
	     sizeof( name_mui ) ) == NULL )
	{
		memory_free(
		 buffer );

		return( NULL );
	}
	if( memory_copy(
	     &( buffer[ 0x0270 ] ),
	     name_test,
	     sizeof( name_test ) ) == NULL )
	{
		memory_free(
		 buffer );

		return( NULL );
	}
	if( memory_copy(
	     &( buffer[ 0x027c ] ),
	     name_item,
	     sizeof( name_item ) ) == NULL )
	{
		memory_free(
		 buffer );

		return( NULL );
	}
	/* Payloads
	 */
	buffer[ 0x0288 ] = 0x01;
	buffer[ 0x0289 ] = 0x02;
	buffer[ 0x028a ] = 0x03;
	buffer[ 0x028b ] = 0x04;

	if( corrupt_payloads != 0 )
	{
		buffer[ 0x03a8 ] = 0xff;
	}
	else
	{
		if( memory_copy(
		     &( buffer[ 0x028c ] ),
		     wrc_test_tools_info_handle_mui_data,
		     sizeof( wrc_test_tools_info_handle_mui_data ) ) == NULL )
		{
			memory_free(
			 buffer );

			return( NULL );
		}
		if( memory_copy(
		     &( buffer[ 0x0374 ] ),
		     wrc_test_tools_info_handle_string_table_data,
		     sizeof( wrc_test_tools_info_handle_string_table_data ) ) == NULL )
		{
			memory_free(
			 buffer );

			return( NULL );
		}
		if( memory_copy(
		     &( buffer[ 0x03a8 ] ),
		     wrc_test_tools_info_handle_message_table_data,
		     sizeof( wrc_test_tools_info_handle_message_table_data ) ) == NULL )
		{
			memory_free(
			 buffer );

			return( NULL );
		}
		if( memory_copy(
		     &( buffer[ 0x0420 ] ),
		     wrc_test_tools_info_handle_version_information_data,
		     sizeof( wrc_test_tools_info_handle_version_information_data ) ) == NULL )
		{
			memory_free(
			 buffer );

			return( NULL );
		}
		if( memory_copy(
		     &( buffer[ 0x071c ] ),
		     wrc_test_tools_info_handle_manifest_data,
		     sizeof( wrc_test_tools_info_handle_manifest_data ) ) == NULL )
		{
			memory_free(
			 buffer );

			return( NULL );
		}
	}
	*rsrc_data_size = buffer_size;

	return( buffer );
}

/* Generates a synthetic PE executable containing an optional .rsrc section
 * Returns a pointer to the allocated buffer or NULL on error
 */
static uint8_t *wrc_test_tools_info_handle_generate_pe_data(
                 const char *section_name,
                 const uint8_t *section_data,
                 size_t section_data_size,
                 uint32_t section_virtual_address,
                 size_t *pe_data_size )
{
	uint8_t *buffer    = NULL;
	size_t buffer_size = 0;

	if( ( section_name == NULL )
	 || ( pe_data_size == NULL ) )
	{
		return( NULL );
	}
	buffer_size = 0x0200 + section_data_size;

	buffer = (uint8_t *) memory_allocate(
	                      buffer_size );

	if( buffer == NULL )
	{
		return( NULL );
	}
	if( memory_set(
	     buffer,
	     0,
	     buffer_size ) == NULL )
	{
		memory_free(
		 buffer );

		return( NULL );
	}
	/* MZ header
	 */
	buffer[ 0 ] = 'M';
	buffer[ 1 ] = 'Z';

	/* Relocation table offset at 0x18 >= 0x40 indicates extended header
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 0x18 ] ),
	 0x0040 );

	/* Extended header offset at 0x3c -> 0x00c0
	 */
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0x3c ] ),
	 0x000000c0UL );

	/* PE signature at 0x00c0
	 */
	buffer[ 0x00c0 ] = 'P';
	buffer[ 0x00c1 ] = 'E';
	buffer[ 0x00c2 ] = 0x00;
	buffer[ 0x00c3 ] = 0x00;

	/* COFF header at 0x00c4 (20 bytes)
	 */
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 0x00c4 ] ),
	 0x014c );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 0x00c6 ] ),
	 1 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 0x00d4 ] ),
	 0 );
	byte_stream_copy_from_uint16_little_endian(
	 &( buffer[ 0x00d6 ] ),
	 0x0102 );

	/* Section table entry 0 at 0x00d8 (40 bytes)
	 */
	if( memory_copy(
	     &( buffer[ 0x00d8 ] ),
	     section_name,
	     5 ) == NULL )
	{
		memory_free(
		 buffer );

		return( NULL );
	}
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0x00e0 ] ),
	 (uint32_t) section_data_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0x00e4 ] ),
	 section_virtual_address );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0x00e8 ] ),
	 (uint32_t) section_data_size );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0x00ec ] ),
	 0x00000200UL );
	byte_stream_copy_from_uint32_little_endian(
	 &( buffer[ 0x00fc ] ),
	 0x40000040UL );

	if( ( section_data != NULL )
	 && ( section_data_size > 0 ) )
	{
		if( memory_copy(
		     &( buffer[ 0x0200 ] ),
		     section_data,
		     section_data_size ) == NULL )
		{
			memory_free(
			 buffer );

			return( NULL );
		}
	}
	*pe_data_size = buffer_size;

	return( buffer );
}

/* Writes a buffer to a temporary file
 * Returns 1 if successful or 0 on error
 */
static int wrc_test_tools_info_handle_write_file(
            const char *filename,
            const uint8_t *data,
            size_t data_size )
{
	FILE *file_stream  = NULL;
	size_t write_count = 0;
	int close_result   = 0;

	file_stream = file_stream_open(
	               filename,
	               FILE_STREAM_BINARY_OPEN_WRITE );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	write_count = file_stream_write(
	               file_stream,
	               data,
	               data_size );

	WRC_TEST_ASSERT_EQUAL_SIZE(
	 "write_count",
	 write_count,
	 data_size );

	close_result = file_stream_close(
	                file_stream );

	file_stream = NULL;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "close_result",
	 close_result,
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

/* Tests the info_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_initialize(
     void )
{
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	int result                      = 0;

#if defined( HAVE_WRC_TEST_MEMORY )
	int number_of_malloc_fail_tests = 8;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = info_handle_initialize(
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

	info_handle = (info_handle_t *) 0x12345678UL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	info_handle = NULL;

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

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test info_handle_initialize with malloc failing
		 */
		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
		/* Test info_handle_initialize with memset failing
		 */
		wrc_test_memset_attempts_before_fail = test_number;

		result = info_handle_initialize(
		          &info_handle,
		          &error );

		if( wrc_test_memset_attempts_before_fail != -1 )
		{
			wrc_test_memset_attempts_before_fail = -1;

			if( info_handle != NULL )
			{
				info_handle_free(
				 &info_handle,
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
			 "info_handle",
			 info_handle );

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
int wrc_test_tools_info_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = info_handle_free(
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

/* Tests the info_handle_signal_abort and info_handle_set_ascii_codepage functions
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_signal_abort_and_codepage(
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

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = info_handle_set_ascii_codepage(
	          NULL,
	          _SYSTEM_STRING( "windows-1252" ),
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

	/* Test regular cases
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "info_handle",
	 info_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "windows-1252" ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_set_ascii_codepage(
	          info_handle,
	          _SYSTEM_STRING( "unsupported-codepage" ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests error cases for the info_handle fprint and open/close functions
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_fprint_errors(
     void )
{
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	int result                 = 0;

	/* Test NULL info_handle arguments
	 */
	result = info_handle_open_input(
	          NULL,
	          _SYSTEM_STRING( "test.exe" ),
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

	result = info_handle_close_input(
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

	result = info_handle_manifest_resource_item_fprint(
	          NULL,
	          1,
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

	result = info_handle_manifest_resource_fprint(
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

	result = info_handle_message_table_resource_item_fprint(
	          NULL,
	          1,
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

	result = info_handle_message_table_resource_fprint(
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

	result = info_handle_mui_resource_item_fprint(
	          NULL,
	          1,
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

	result = info_handle_mui_resource_fprint(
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

	result = info_handle_string_table_resource_item_fprint(
	          NULL,
	          1,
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

	result = info_handle_string_table_resource_fprint(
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

	result = info_handle_version_information_resource_item_fprint(
	          NULL,
	          1,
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

	result = info_handle_version_information_resource_fprint(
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

	result = info_handle_resource_hierarchy_fprint_resource_item(
	          NULL,
	          NULL,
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

	result = info_handle_resource_hierarchy_fprint(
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

	result = info_handle_stream_fprint(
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

	/* Test NULL resource_item arguments with initialized info_handle
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "non_existent_wrc_test_tools_info_handle.exe" ),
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

	result = info_handle_close_input(
	          info_handle,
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

	result = info_handle_manifest_resource_item_fprint(
	          info_handle,
	          1,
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

	result = info_handle_message_table_resource_item_fprint(
	          info_handle,
	          1,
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

	result = info_handle_mui_resource_item_fprint(
	          info_handle,
	          1,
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

	result = info_handle_string_table_resource_item_fprint(
	          info_handle,
	          1,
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

	result = info_handle_version_information_resource_item_fprint(
	          info_handle,
	          1,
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

	result = info_handle_resource_hierarchy_fprint_resource_item(
	          info_handle,
	          NULL,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests info_handle open, fprint, hierarchy fprint, and close on synthetic PE and WRC inputs
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_open_and_fprint(
     void )
{
	uint8_t corrupt_rsrc[ 16 ];

	FILE *notify_stream             = NULL;
	info_handle_t *info_handle      = NULL;
	libcerror_error_t *error        = NULL;
	uint8_t *pe_data                = NULL;
	uint8_t *rsrc_data              = NULL;
	void *memset_result             = NULL;
	size_t pe_data_size             = 0;
	size_t rsrc_data_size           = 0;
	int result                      = 0;

#if defined( HAVE_WRC_TEST_MEMORY )
	int number_of_malloc_fail_tests = 300;
	int test_number                 = 0;
#endif

	notify_stream = tmpfile();

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	/* 1. Test valid PE executable containing a full .rsrc section
	 */
	rsrc_data = wrc_test_tools_info_handle_generate_rsrc_data(
	             0x00001000UL,
	             0,
	             &rsrc_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "rsrc_data",
	 rsrc_data );

	pe_data = wrc_test_tools_info_handle_generate_pe_data(
	           ".rsrc",
	           rsrc_data,
	           rsrc_data_size,
	           0x00001000UL,
	           &pe_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "pe_data",
	 pe_data );

	result = wrc_test_tools_info_handle_write_file(
	          "wrc_test_tools_info_handle.exe",
	          pe_data,
	          pe_data_size );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 pe_data );

	pe_data = NULL;

	memory_free(
	 rsrc_data );

	rsrc_data = NULL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "wrc_test_tools_info_handle.exe" ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_stream_fprint(
	          info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_resource_hierarchy_fprint(
	          info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WRC_TEST_MEMORY )
	/* Test individual resource fprint functions with malloc failing
	 */
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_manifest_resource_fprint(
		          info_handle,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			break;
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
	}
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_message_table_resource_fprint(
		          info_handle,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			break;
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
	}
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_mui_resource_fprint(
		          info_handle,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			break;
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
	}
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_string_table_resource_fprint(
		          info_handle,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			break;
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
	}
	for( test_number = 0;
	     test_number < 60;
	     test_number++ )
	{
		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_version_information_resource_fprint(
		          info_handle,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			break;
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
	}
	/* Test info_handle_stream_fprint with malloc failing
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_stream_fprint(
		          info_handle,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			break;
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
	}
	/* Test info_handle_resource_hierarchy_fprint with malloc failing
	 */
	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_resource_hierarchy_fprint(
		          info_handle,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			break;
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
	}
#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

	result = info_handle_close_input(
	          info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_WRC_TEST_MEMORY )
	/* Test info_handle_open_input on PE executable with malloc failing
	 */
	for( test_number = 0;
	     test_number < 120;
	     test_number++ )
	{
		result = info_handle_initialize(
		          &info_handle,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		wrc_test_malloc_attempts_before_fail = test_number;

		result = info_handle_open_input(
		          info_handle,
		          _SYSTEM_STRING( "wrc_test_tools_info_handle.exe" ),
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			info_handle_close_input(
			 info_handle,
			 NULL );
			info_handle_free(
			 &info_handle,
			 NULL );

			break;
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

			result = info_handle_free(
			          &info_handle,
			          &error );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );
		}
	}
#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

	/* 2. Test PE executable containing corrupt resource payloads
	 */
	rsrc_data = wrc_test_tools_info_handle_generate_rsrc_data(
	             0x00001000UL,
	             1,
	             &rsrc_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "rsrc_data",
	 rsrc_data );

	pe_data = wrc_test_tools_info_handle_generate_pe_data(
	           ".rsrc",
	           rsrc_data,
	           rsrc_data_size,
	           0x00001000UL,
	           &pe_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "pe_data",
	 pe_data );

	result = wrc_test_tools_info_handle_write_file(
	          "wrc_test_tools_info_handle.exe",
	          pe_data,
	          pe_data_size );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 pe_data );

	pe_data = NULL;

	memory_free(
	 rsrc_data );

	rsrc_data = NULL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "wrc_test_tools_info_handle.exe" ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_manifest_resource_fprint(
	          info_handle,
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

	result = info_handle_message_table_resource_fprint(
	          info_handle,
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

	result = info_handle_mui_resource_fprint(
	          info_handle,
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

	result = info_handle_string_table_resource_fprint(
	          info_handle,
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

	result = info_handle_version_information_resource_fprint(
	          info_handle,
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

	result = info_handle_stream_fprint(
	          info_handle,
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

	result = info_handle_close_input(
	          info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 2b. Test PE executable containing zero-sized resource payloads
	 */
	rsrc_data = wrc_test_tools_info_handle_generate_rsrc_data(
	             0x00001000UL,
	             2,
	             &rsrc_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "rsrc_data",
	 rsrc_data );

	pe_data = wrc_test_tools_info_handle_generate_pe_data(
	           ".rsrc",
	           rsrc_data,
	           rsrc_data_size,
	           0x00001000UL,
	           &pe_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "pe_data",
	 pe_data );

	result = wrc_test_tools_info_handle_write_file(
	          "wrc_test_tools_info_handle.exe",
	          pe_data,
	          pe_data_size );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 pe_data );

	pe_data = NULL;

	memory_free(
	 rsrc_data );

	rsrc_data = NULL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "wrc_test_tools_info_handle.exe" ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_message_table_resource_fprint(
	          info_handle,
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

	result = info_handle_mui_resource_fprint(
	          info_handle,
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

	result = info_handle_string_table_resource_fprint(
	          info_handle,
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

	result = info_handle_version_information_resource_fprint(
	          info_handle,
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

	result = info_handle_close_input(
	          info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 3. Test PE executable without a .rsrc section
	 */
	memset_result = memory_set(
	                 corrupt_rsrc,
	                 0xff,
	                 sizeof( corrupt_rsrc ) );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "memset_result",
	 memset_result );

	pe_data = wrc_test_tools_info_handle_generate_pe_data(
	           ".text",
	           corrupt_rsrc,
	           sizeof( corrupt_rsrc ),
	           0x00001000UL,
	           &pe_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "pe_data",
	 pe_data );

	result = wrc_test_tools_info_handle_write_file(
	          "wrc_test_tools_info_handle.exe",
	          pe_data,
	          pe_data_size );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 pe_data );

	pe_data = NULL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "wrc_test_tools_info_handle.exe" ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 4. Test PE executable with corrupt .rsrc section
	 */
	pe_data = wrc_test_tools_info_handle_generate_pe_data(
	           ".rsrc",
	           corrupt_rsrc,
	           sizeof( corrupt_rsrc ),
	           0x00001000UL,
	           &pe_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "pe_data",
	 pe_data );

	result = wrc_test_tools_info_handle_write_file(
	          "wrc_test_tools_info_handle.exe",
	          pe_data,
	          pe_data_size );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 pe_data );

	pe_data = NULL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "wrc_test_tools_info_handle.exe" ),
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 5. Test raw .rsrc stream file (without MZ/PE signature)
	 */
	rsrc_data = wrc_test_tools_info_handle_generate_rsrc_data(
	             0x00000000UL,
	             0,
	             &rsrc_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "rsrc_data",
	 rsrc_data );

	result = wrc_test_tools_info_handle_write_file(
	          "wrc_test_tools_info_handle.rsrc",
	          rsrc_data,
	          rsrc_data_size );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 rsrc_data );

	rsrc_data = NULL;

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	info_handle->notify_stream = notify_stream;

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "wrc_test_tools_info_handle.rsrc" ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Closing raw .rsrc without EXE file exercises libexe_file_close error path
	 */
	result = info_handle_close_input(
	          info_handle,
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* 6. Test corrupt raw .rsrc stream file (without MZ/PE signature)
	 */
	result = wrc_test_tools_info_handle_write_file(
	          "wrc_test_tools_info_handle.rsrc",
	          corrupt_rsrc,
	          sizeof( corrupt_rsrc ) );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "wrc_test_tools_info_handle.rsrc" ),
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

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	fclose(
	 notify_stream );

	remove(
	 "wrc_test_tools_info_handle.exe" );
	remove(
	 "wrc_test_tools_info_handle.rsrc" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( pe_data != NULL )
	{
		memory_free(
		 pe_data );
	}
	if( rsrc_data != NULL )
	{
		memory_free(
		 rsrc_data );
	}
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	remove(
	 "wrc_test_tools_info_handle.exe" );
	remove(
	 "wrc_test_tools_info_handle.rsrc" );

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
	 "info_handle_initialize",
	 wrc_test_tools_info_handle_initialize );

	WRC_TEST_RUN(
	 "info_handle_free",
	 wrc_test_tools_info_handle_free );

	WRC_TEST_RUN(
	 "info_handle_signal_abort_and_codepage",
	 wrc_test_tools_info_handle_signal_abort_and_codepage );

	WRC_TEST_RUN(
	 "info_handle_fprint_errors",
	 wrc_test_tools_info_handle_fprint_errors );

	WRC_TEST_RUN(
	 "info_handle_open_and_fprint",
	 wrc_test_tools_info_handle_open_and_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
