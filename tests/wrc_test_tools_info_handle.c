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

#include "wrc_test_libbfio.h"
#include "wrc_test_libcerror.h"
#include "wrc_test_libwrc.h"
#include "wrc_test_macros.h"
#include "wrc_test_memory.h"
#include "wrc_test_unused.h"

#include "../wrctools/info_handle.h"

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )
#include "../libwrc/libwrc_data_descriptor.h"
#include "../libwrc/libwrc_io_handle.h"
#include "../libwrc/libwrc_resource_node_entry.h"
#include "../libwrc/libwrc_stream.h"
#endif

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

/* Writes a PE executable with a resource section to a file and opens it with a new info handle
 * Returns 1 if successful or 0 if not
 */
static int wrc_test_tools_info_handle_open_resource_section(
            const char *filename,
            const system_character_t *system_filename,
            const uint8_t *rsrc_data,
            size_t rsrc_data_size,
            FILE *notify_stream,
            info_handle_t **info_handle )
{
	uint8_t *pe_data    = NULL;
	size_t pe_data_size = 0;
	int result          = 0;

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
	          filename,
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
	          info_handle,
	          NULL );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	( *info_handle )->notify_stream = notify_stream;

	result = info_handle_open_input(
	          *info_handle,
	          system_filename,
	          NULL );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( pe_data != NULL )
	{
		memory_free(
		 pe_data );
	}
	return( 0 );
}

/* Tests the info_handle fprint functions on damaged resources
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_fprint_damaged_resources(
     void )
{
	/* Every entry sets up to 2 parts of the resource section, which must make printing fail
	 */
	struct
	{
		size_t offset1;
		size_t data_size1;
		uint8_t data1[ 4 ];
		size_t offset2;
		size_t data_size2;
		uint8_t data2[ 4 ];
		int (*fprint)(info_handle_t *, libcerror_error_t **);
	}
	damages[ 10 ] = {
		/* Manifest that is not valid UTF-8 */
		{ 0x071c, 2, { 0xff, 0xff, 0x00, 0x00 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_manifest_resource_fprint },
		/* UTF-16 message with an unpaired surrogate */
		{ 0x03c6, 4, { 0x01, 0x00, 0x00, 0xd8 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_message_table_resource_fprint },
		/* MUI main name, MUI name and language with an odd number of bytes */
		{ 0x028c + 0x58, 2, { 0x29, 0x00, 0x00, 0x00 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_mui_resource_fprint },
		{ 0x028c + 0x68, 2, { 0x0d, 0x00, 0x00, 0x00 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_mui_resource_fprint },
		{ 0x028c + 0x80, 2, { 0x0b, 0x00, 0x00, 0x00 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_mui_resource_fprint },
		/* String with an unpaired UTF-16 surrogate */
		{ 0x0374 + 18, 2, { 0x00, 0xd8, 0x00, 0x00 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_string_table_resource_fprint },
		/* Resource type name with an unpaired UTF-16 surrogate */
		{ 0x0272, 2, { 0x00, 0xd8, 0x00, 0x00 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_stream_fprint },
		{ 0x0272, 2, { 0x00, 0xd8, 0x00, 0x00 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_resource_hierarchy_fprint },
		/* Resource item name with an unpaired UTF-16 surrogate */
		{ 0x027e, 2, { 0x00, 0xd8, 0x00, 0x00 }, 0, 0, { 0x00, 0x00, 0x00, 0x00 }, &info_handle_resource_hierarchy_fprint },
		/* Sub item that uses the resource item name with an unpaired UTF-16 surrogate */
		{ 0x027e, 2, { 0x00, 0xd8, 0x00, 0x00 }, 0x0188, 4, { 0x7c, 0x02, 0x00, 0x80 }, &info_handle_resource_hierarchy_fprint } };

	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	uint8_t *rsrc_data         = NULL;
	size_t rsrc_data_size      = 0;
	int damage_index           = 0;
	int result                 = 0;

	notify_stream = tmpfile();

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	for( damage_index = 0;
	     damage_index < 10;
	     damage_index++ )
	{
		rsrc_data = wrc_test_tools_info_handle_generate_rsrc_data(
		             0x00001000UL,
		             0,
		             &rsrc_data_size );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "rsrc_data",
		 rsrc_data );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "rsrc_data",
		 memory_copy(
		  &( rsrc_data[ damages[ damage_index ].offset1 ] ),
		  damages[ damage_index ].data1,
		  damages[ damage_index ].data_size1 ) );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "rsrc_data",
		 memory_copy(
		  &( rsrc_data[ damages[ damage_index ].offset2 ] ),
		  damages[ damage_index ].data2,
		  damages[ damage_index ].data_size2 ) );

		result = wrc_test_tools_info_handle_open_resource_section(
		          "wrc_test_tools_info_handle_damaged.exe",
		          _SYSTEM_STRING( "wrc_test_tools_info_handle_damaged.exe" ),
		          rsrc_data,
		          rsrc_data_size,
		          notify_stream,
		          &info_handle );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		memory_free(
		 rsrc_data );

		rsrc_data = NULL;

		result = damages[ damage_index ].fprint(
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
	}
	fclose(
	 notify_stream );

	remove(
	 "wrc_test_tools_info_handle_damaged.exe" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "wrc_test_tools_info_handle_damaged.exe" );

	return( 0 );
}

/* Tests the info_handle fprint functions when the resource data cannot be read
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_fprint_read_failures(
     void )
{
	int (*fprint_functions[ 5 ])(info_handle_t *, libcerror_error_t **) = {
		&info_handle_manifest_resource_fprint,
		&info_handle_message_table_resource_fprint,
		&info_handle_mui_resource_fprint,
		&info_handle_string_table_resource_fprint,
		&info_handle_version_information_resource_fprint };

	FILE *notify_stream        = NULL;
	info_handle_t *info_handle = NULL;
	libcerror_error_t *error   = NULL;
	uint8_t *rsrc_data         = NULL;
	size_t rsrc_data_size      = 0;
	int function_index         = 0;
	int result                 = 0;

	/* Initialize test
	 */
	notify_stream = tmpfile();

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	rsrc_data = wrc_test_tools_info_handle_generate_rsrc_data(
	             0x00001000UL,
	             0,
	             &rsrc_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "rsrc_data",
	 rsrc_data );

	result = wrc_test_tools_info_handle_open_resource_section(
	          "wrc_test_tools_info_handle_read.exe",
	          _SYSTEM_STRING( "wrc_test_tools_info_handle_read.exe" ),
	          rsrc_data,
	          rsrc_data_size,
	          notify_stream,
	          &info_handle );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 rsrc_data );

	rsrc_data = NULL;

	/* Reading from a closed file IO handle fails
	 */
	result = libbfio_handle_close(
	          info_handle->resource_section_file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	for( function_index = 0;
	     function_index < 5;
	     function_index++ )
	{
		result = fprint_functions[ function_index ](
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
	}
	/* Closing the resource stream fails as its file IO handle was already closed
	 */
	result = info_handle_free(
	          &info_handle,
	          &error );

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

	fclose(
	 notify_stream );

	remove(
	 "wrc_test_tools_info_handle_read.exe" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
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
	 "wrc_test_tools_info_handle_read.exe" );

	return( 0 );
}

/* Tests the info_handle functions with an incomplete info handle
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_incomplete(
     void )
{
	info_handle_t *info_handle             = NULL;
	libcerror_error_t *error               = NULL;
	libexe_file_t *input_exe_file          = NULL;
	libwrc_stream_t *input_resource_stream = NULL;
	int result                             = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing input EXE file
	 */
	input_exe_file              = info_handle->input_exe_file;
	info_handle->input_exe_file = NULL;

	result = info_handle_signal_abort(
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

	info_handle->input_exe_file = input_exe_file;

	/* Missing input resource stream
	 */
	input_resource_stream              = info_handle->input_resource_stream;
	info_handle->input_resource_stream = NULL;

	result = wrc_test_tools_info_handle_write_file(
	          "wrc_test_tools_info_handle_incomplete.rsrc",
	          (const uint8_t *) "test",
	          4 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_open_input(
	          info_handle,
	          _SYSTEM_STRING( "wrc_test_tools_info_handle_incomplete.rsrc" ),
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

	info_handle->input_resource_stream = input_resource_stream;

	result = info_handle_free(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	remove(
	 "wrc_test_tools_info_handle_incomplete.rsrc" );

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
	remove(
	 "wrc_test_tools_info_handle_incomplete.rsrc" );

	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

/* Retrieves the resource node entry of a specific resource type, its first item or its first language
 * Returns 1 if successful or 0 if not
 */
static int wrc_test_tools_info_handle_get_node_entry(
            info_handle_t *info_handle,
            uint32_t resource_type,
            int node_level,
            libwrc_resource_node_entry_t **resource_node_entry )
{
	libcdata_tree_node_t *node     = NULL;
	libcdata_tree_node_t *sub_node = NULL;
	int number_of_sub_nodes        = 0;
	int sub_node_index             = 0;

	node = ( (libwrc_internal_stream_t *) info_handle->input_resource_stream )->resources_root_node;

	if( libcdata_tree_node_get_number_of_sub_nodes(
	     node,
	     &number_of_sub_nodes,
	     NULL ) != 1 )
	{
		return( 0 );
	}
	for( sub_node_index = 0;
	     sub_node_index < number_of_sub_nodes;
	     sub_node_index++ )
	{
		if( ( libcdata_tree_node_get_sub_node_by_index(
		       node,
		       sub_node_index,
		       &sub_node,
		       NULL ) != 1 )
		 || ( libcdata_tree_node_get_value(
		       sub_node,
		       (intptr_t **) resource_node_entry,
		       NULL ) != 1 ) )
		{
			return( 0 );
		}
		if( ( *resource_node_entry )->identifier == resource_type )
		{
			break;
		}
	}
	if( sub_node_index >= number_of_sub_nodes )
	{
		return( 0 );
	}
	while( node_level > 0 )
	{
		node = sub_node;

		if( ( libcdata_tree_node_get_sub_node_by_index(
		       node,
		       0,
		       &sub_node,
		       NULL ) != 1 )
		 || ( libcdata_tree_node_get_value(
		       sub_node,
		       (intptr_t **) resource_node_entry,
		       NULL ) != 1 ) )
		{
			return( 0 );
		}
		node_level--;
	}
	return( 1 );
}

/* Tests the info_handle_signal_abort function with a resource stream without an IO handle
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_signal_abort_without_io_handle(
     void )
{
	info_handle_t *info_handle                = NULL;
	libcerror_error_t *error                  = NULL;
	libwrc_internal_stream_t *internal_stream = NULL;
	libwrc_io_handle_t *io_handle             = NULL;
	int result                                = 0;

	/* Initialize test
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	internal_stream            = (libwrc_internal_stream_t *) info_handle->input_resource_stream;
	io_handle                  = internal_stream->io_handle;
	internal_stream->io_handle = NULL;

	result = info_handle_signal_abort(
	          info_handle,
	          &error );

	internal_stream->io_handle = io_handle;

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
	result = info_handle_free(
	          &info_handle,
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
	if( info_handle != NULL )
	{
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the info_handle fprint functions with a manifest string and MUI names
 * that are larger than the maximum allocation size
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_fprint_large_strings(
     void )
{
	/* The offsets of the MUI main name, MUI name and language value descriptors
	 */
	size_t mui_name_offsets[ 3 ] = { 0x54, 0x64, 0x7c };

	/* The first string is that of the manifest, the others are the MUI names
	 * With wide system characters a MUI name that fits in the data cannot be too large
	 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
	int number_of_strings = 1;
#else
	int number_of_strings = 4;
#endif

	FILE *notify_stream                               = NULL;
	info_handle_t *info_handle                        = NULL;
	libbfio_handle_t *file_io_handle                  = NULL;
	libbfio_handle_t *section_file_io_handle          = NULL;
	libcerror_error_t *error                          = NULL;
	libwrc_internal_stream_t *internal_stream         = NULL;
	libwrc_resource_node_entry_t *resource_node_entry = NULL;
	uint8_t *data                                     = NULL;
	uint8_t *rsrc_data                                = NULL;
	size_t rsrc_data_size                             = 0;
	int result                                        = 0;
	int string_index                                  = 0;

	/* Initialize test
	 */
	data = (uint8_t *) memory_allocate(
	                    MEMORY_MAXIMUM_ALLOCATION_SIZE );

	if( data == NULL )
	{
		/* Not enough memory to run this test
		 */
		return( 1 );
	}
	notify_stream = tmpfile();

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "notify_stream",
	 notify_stream );

	rsrc_data = wrc_test_tools_info_handle_generate_rsrc_data(
	             0x00001000UL,
	             0,
	             &rsrc_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "rsrc_data",
	 rsrc_data );

	result = wrc_test_tools_info_handle_open_resource_section(
	          "wrc_test_tools_info_handle_large.exe",
	          _SYSTEM_STRING( "wrc_test_tools_info_handle_large.exe" ),
	          rsrc_data,
	          rsrc_data_size,
	          notify_stream,
	          &info_handle );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 rsrc_data );

	rsrc_data = NULL;

	/* The data is valid as an UTF-8 manifest and as UTF-16 MUI names
	 * of the character U+4e4e, which needs 3 bytes in UTF-8
	 */
	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 memory_set(
	  data,
	  0x4e,
	  MEMORY_MAXIMUM_ALLOCATION_SIZE ) );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          data,
	          MEMORY_MAXIMUM_ALLOCATION_SIZE,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Let the resource stream read from the large data
	 */
	internal_stream                 = (libwrc_internal_stream_t *) info_handle->input_resource_stream;
	section_file_io_handle          = internal_stream->file_io_handle;
	internal_stream->file_io_handle = file_io_handle;

	for( string_index = 0;
	     string_index < number_of_strings;
	     string_index++ )
	{
		if( string_index > 0 )
		{
			/* A MUI header with a single value descriptor that is set
			 */
			WRC_TEST_ASSERT_IS_NOT_NULL(
			 "data",
			 memory_copy(
			  data,
			  wrc_test_tools_info_handle_mui_data,
			  0x54 ) );

			WRC_TEST_ASSERT_IS_NOT_NULL(
			 "data",
			 memory_set(
			  &( data[ 0x54 ] ),
			  0,
			  0x84 - 0x54 ) );

			byte_stream_copy_from_uint32_little_endian(
			 &( data[ 4 ] ),
			 MEMORY_MAXIMUM_ALLOCATION_SIZE );
			byte_stream_copy_from_uint32_little_endian(
			 &( data[ mui_name_offsets[ string_index - 1 ] ] ),
			 0x84 );
			byte_stream_copy_from_uint32_little_endian(
			 &( data[ mui_name_offsets[ string_index - 1 ] + 4 ] ),
			 ( MEMORY_MAXIMUM_ALLOCATION_SIZE / 4 ) * 3 );
		}
		result = wrc_test_tools_info_handle_get_node_entry(
		          info_handle,
		          ( string_index == 0 ) ? LIBWRC_RESOURCE_IDENTIFIER_MANIFEST : 0x80000268UL,
		          2,
		          &resource_node_entry );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		resource_node_entry->data_descriptor->virtual_address = internal_stream->io_handle->virtual_address;
		resource_node_entry->data_descriptor->size            = (uint32_t) MEMORY_MAXIMUM_ALLOCATION_SIZE;

		if( string_index == 0 )
		{
			result = info_handle_manifest_resource_fprint(
			          info_handle,
			          &error );
		}
		else
		{
			result = info_handle_mui_resource_fprint(
			          info_handle,
			          &error );
		}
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
	internal_stream->file_io_handle = section_file_io_handle;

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

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 data );

	fclose(
	 notify_stream );

	remove(
	 "wrc_test_tools_info_handle_large.exe" );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( info_handle != NULL )
	{
		if( section_file_io_handle != NULL )
		{
			( (libwrc_internal_stream_t *) info_handle->input_resource_stream )->file_io_handle = section_file_io_handle;
		}
		info_handle_free(
		 &info_handle,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( rsrc_data != NULL )
	{
		memory_free(
		 rsrc_data );
	}
	if( data != NULL )
	{
		memory_free(
		 data );
	}
	if( notify_stream != NULL )
	{
		fclose(
		 notify_stream );
	}
	remove(
	 "wrc_test_tools_info_handle_large.exe" );

	return( 0 );
}

/* Frees an IO handle but returns an error
 * Returns -1
 */
static int wrc_test_tools_info_handle_failing_io_free(
            intptr_t **io_handle,
            libcerror_error_t **error WRC_TEST_ATTRIBUTE_UNUSED )
{
	WRC_TEST_UNREFERENCED_PARAMETER( error )

	*io_handle = NULL;

	return( -1 );
}

/* Tests the info_handle_free function with input that cannot be freed or closed
 * Returns 1 if successful or 0 if not
 */
int wrc_test_tools_info_handle_free_failures(
     void )
{
	info_handle_t *info_handle       = NULL;
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	uint8_t *pe_data                 = NULL;
	size_t pe_data_size              = 0;
	int io_handle                    = 0;
	int result                       = 0;

	/* A resource section file IO handle that cannot be freed
	 */
	result = info_handle_initialize(
	          &info_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_handle_initialize(
	          &( info_handle->resource_section_file_io_handle ),
	          (intptr_t *) &io_handle,
	          &wrc_test_tools_info_handle_failing_io_free,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          LIBBFIO_FLAG_IO_HANDLE_MANAGED,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = info_handle_free(
	          &info_handle,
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

	WRC_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	/* An input EXE file that cannot be closed
	 */
	pe_data = wrc_test_tools_info_handle_generate_pe_data(
	           ".rsrc",
	           (const uint8_t *) "test",
	           4,
	           0x00001000UL,
	           &pe_data_size );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "pe_data",
	 pe_data );

	result = libbfio_memory_range_initialize(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          pe_data,
	          pe_data_size,
	          &error );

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

	result = libexe_file_open_file_io_handle(
	          info_handle->input_exe_file,
	          file_io_handle,
	          LIBEXE_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Closing the EXE file fails as its file IO handle was already closed
	 */
	result = libbfio_handle_close(
	          file_io_handle,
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
	 -1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	WRC_TEST_ASSERT_IS_NULL(
	 "info_handle",
	 info_handle );

	result = libbfio_handle_free(
	          &file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	memory_free(
	 pe_data );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( pe_data != NULL )
	{
		memory_free(
		 pe_data );
	}
	return( 0 );
}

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

	WRC_TEST_RUN(
	 "info_handle_incomplete",
	 wrc_test_tools_info_handle_incomplete );

	WRC_TEST_RUN(
	 "info_handle_fprint_damaged_resources",
	 wrc_test_tools_info_handle_fprint_damaged_resources );

	WRC_TEST_RUN(
	 "info_handle_fprint_read_failures",
	 wrc_test_tools_info_handle_fprint_read_failures );

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

	WRC_TEST_RUN(
	 "info_handle_free_failures",
	 wrc_test_tools_info_handle_free_failures );

	WRC_TEST_RUN(
	 "info_handle_signal_abort_without_io_handle",
	 wrc_test_tools_info_handle_signal_abort_without_io_handle );

	WRC_TEST_RUN(
	 "info_handle_fprint_large_strings",
	 wrc_test_tools_info_handle_fprint_large_strings );

#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
