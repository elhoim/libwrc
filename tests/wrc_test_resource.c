/*
 * Library resource type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "wrc_test_libbfio.h"
#include "wrc_test_libcdata.h"
#include "wrc_test_libcerror.h"
#include "wrc_test_libwrc.h"
#include "wrc_test_macros.h"
#include "wrc_test_memory.h"
#include "wrc_test_unused.h"

#include "../libwrc/libwrc_data_descriptor.h"
#include "../libwrc/libwrc_definitions.h"
#include "../libwrc/libwrc_io_handle.h"
#include "../libwrc/libwrc_language_entry.h"
#include "../libwrc/libwrc_language_table.h"
#include "../libwrc/libwrc_libfvalue.h"
#include "../libwrc/libwrc_manifest_values.h"
#include "../libwrc/libwrc_message_table_values.h"
#include "../libwrc/libwrc_mui_values.h"
#include "../libwrc/libwrc_resource.h"
#include "../libwrc/libwrc_resource_node_entry.h"
#include "../libwrc/libwrc_string_values.h"
#include "../libwrc/libwrc_version_values.h"

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

uint8_t wrc_test_resource_manifest_data1[ 381 ] = {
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

uint8_t wrc_test_resource_message_table_data1[ 120 ] = {
	0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00,
	0xe8, 0x03, 0x00, 0x00, 0xe8, 0x03, 0x00, 0x00, 0x54, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
	0x43, 0x61, 0x74, 0x65, 0x67, 0x6f, 0x72, 0x79, 0x0d, 0x0a, 0x00, 0x00, 0x28, 0x00, 0x00, 0x00,
	0x4d, 0x79, 0x20, 0x6d, 0x65, 0x73, 0x73, 0x61, 0x67, 0x65, 0x20, 0x77, 0x69, 0x74, 0x68, 0x20,
	0x70, 0x61, 0x72, 0x61, 0x6d, 0x65, 0x74, 0x65, 0x72, 0x73, 0x20, 0x25, 0x31, 0x20, 0x25, 0x32,
	0x2e, 0x0d, 0x0a, 0x00, 0x24, 0x00, 0x00, 0x00, 0x4d, 0x79, 0x20, 0x6d, 0x65, 0x73, 0x73, 0x61,
	0x67, 0x65, 0x20, 0x77, 0x69, 0x74, 0x68, 0x6f, 0x75, 0x74, 0x20, 0x70, 0x61, 0x72, 0x61, 0x6d,
	0x65, 0x74, 0x65, 0x72, 0x73, 0x0d, 0x0a, 0x00 };

uint8_t wrc_test_resource_mui_data1[ 232 ] = {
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

uint8_t wrc_test_resource_string_table_data1[ 50 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x09, 0x00, 0x4d, 0x00, 0x79, 0x00, 0x20, 0x00, 0x73, 0x00, 0x74, 0x00, 0x72, 0x00, 0x69, 0x00,
	0x6e, 0x00, 0x67, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00 };

uint8_t wrc_test_resource_version_data1[ 764 ] = {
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

uint8_t wrc_test_resource_version_data2[ 256 ] = {
	0x00, 0x01, 0x36, 0x00, 0x00, 0x00, 0x56, 0x00, 0x53, 0x00, 0x5f, 0x00, 0x56, 0x00, 0x45, 0x00,
	0x52, 0x00, 0x53, 0x00, 0x49, 0x00, 0x4f, 0x00, 0x4e, 0x00, 0x5f, 0x00, 0x49, 0x00, 0x4e, 0x00,
	0x46, 0x00, 0x4f, 0x00, 0x00, 0x00, 0x00, 0x00, 0xbd, 0x04, 0xef, 0xfe, 0x00, 0x00, 0x01, 0x00,
	0x02, 0x00, 0x01, 0x00, 0x04, 0x00, 0x03, 0x00, 0x06, 0x00, 0x05, 0x00, 0x08, 0x00, 0x07, 0x00,
	0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x54, 0x00, 0x00, 0x00, 0x01, 0x00, 0x53, 0x00, 0x74, 0x00, 0x72, 0x00, 0x69, 0x00, 0x6e, 0x00,
	0x67, 0x00, 0x46, 0x00, 0x69, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x49, 0x00, 0x6e, 0x00, 0x66, 0x00,
	0x6f, 0x00, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x2c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x30, 0x00,
	0x34, 0x00, 0x30, 0x00, 0x39, 0x00, 0x30, 0x00, 0x34, 0x00, 0x65, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x0c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x4c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x56, 0x00, 0x61, 0x00, 0x72, 0x00,
	0x46, 0x00, 0x69, 0x00, 0x6c, 0x00, 0x65, 0x00, 0x49, 0x00, 0x6e, 0x00, 0x66, 0x00, 0x6f, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x24, 0x00, 0x04, 0x00, 0x00, 0x00, 0x54, 0x00, 0x72, 0x00, 0x61, 0x00,
	0x6e, 0x00, 0x73, 0x00, 0x6c, 0x00, 0x61, 0x00, 0x74, 0x00, 0x69, 0x00, 0x6f, 0x00, 0x6e, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x09, 0x04, 0xe4, 0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

uint8_t wrc_test_resource_message_table_data2[ 36 ] = {
	0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
	0x0c, 0x00, 0x01, 0x00, 0x48, 0x00, 0x69, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
	0x61, 0x62, 0x00, 0x00 };

/* Tests the libwrc_resource_initialize function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_initialize(
     void )
{
	libcdata_tree_node_t *resource_node               = NULL;
	libcerror_error_t *error                          = NULL;
	libwrc_resource_t *resource                       = NULL;
	libwrc_resource_node_entry_t *resource_node_entry = NULL;
	int result                                        = 0;

#if defined( HAVE_WRC_TEST_MEMORY )
	int number_of_malloc_fail_tests                   = 1;
	int number_of_memset_fail_tests                   = 1;
	int test_number                                   = 0;
#endif

	/* Initialize test
	 */
	result = libwrc_resource_node_entry_initialize(
	          &resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource_node_entry",
	 resource_node_entry );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_initialize(
	          &resource_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource_node",
	 resource_node );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_set_value(
	          resource_node,
	          (intptr_t *) resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	resource_node_entry = NULL;

	/* Test regular cases
	 */
	result = libwrc_resource_initialize(
	          &resource,
	          NULL,
	          NULL,
	          resource_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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
	result = libwrc_resource_initialize(
	          NULL,
	          NULL,
	          NULL,
	          resource_node,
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

	result = libwrc_resource_initialize(
	          &resource,
	          NULL,
	          NULL,
	          resource_node,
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

	resource = NULL;

	result = libwrc_resource_initialize(
	          &resource,
	          NULL,
	          NULL,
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

#if defined( HAVE_WRC_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libwrc_resource_initialize with malloc failing
		 */
		wrc_test_malloc_attempts_before_fail = test_number;

		result = libwrc_resource_initialize(
		          &resource,
		          NULL,
		          NULL,
		          resource_node,
		          &error );

		if( wrc_test_malloc_attempts_before_fail != -1 )
		{
			wrc_test_malloc_attempts_before_fail = -1;

			if( resource != NULL )
			{
				libwrc_resource_free(
				 &resource,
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
			 "resource",
			 resource );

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
		/* Test libwrc_resource_initialize with memset failing
		 */
		wrc_test_memset_attempts_before_fail = test_number;

		result = libwrc_resource_initialize(
		          &resource,
		          NULL,
		          NULL,
		          resource_node,
		          &error );

		if( wrc_test_memset_attempts_before_fail != -1 )
		{
			wrc_test_memset_attempts_before_fail = -1;

			if( resource != NULL )
			{
				libwrc_resource_free(
				 &resource,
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
			 "resource",
			 resource );

			WRC_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libcdata_tree_node_free(
	          &resource_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_resource_node_entry_free,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "resource_node",
	 resource_node );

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
	if( resource != NULL )
	{
		libwrc_resource_free(
		 &resource,
		 NULL );
	}
	if( resource_node != NULL )
	{
		libcdata_tree_node_free(
		 &resource_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_resource_node_entry_free,
		 NULL );
	}
	if( resource_node_entry != NULL )
	{
		libwrc_resource_node_entry_free(
		 &resource_node_entry,
		 NULL );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

/* Tests the libwrc_resource_free function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libwrc_resource_free(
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

/* Tests the libwrc_resource_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_get_identifier(
     libwrc_resource_t *resource )
{
	libcerror_error_t *error = NULL;
	uint32_t identifier      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_resource_get_identifier(
	          resource,
	          &identifier,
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
	result = libwrc_resource_get_identifier(
	          NULL,
	          &identifier,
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

	result = libwrc_resource_get_identifier(
	          resource,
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

/* Tests the libwrc_resource_get_utf8_name_size function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_get_utf8_name_size(
     libwrc_resource_t *resource )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	size_t utf8_name_size    = 0;

	/* Test regular cases
	 */
	result = libwrc_resource_get_utf8_name_size(
	          resource,
	          &utf8_name_size,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_name_size",
	 utf8_name_size,
	 (size_t) 5 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_resource_get_utf8_name_size(
	          NULL,
	          &utf8_name_size,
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

	result = libwrc_resource_get_utf8_name_size(
	          resource,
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

/* Tests the libwrc_resource_get_utf8_name function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_get_utf8_name(
     libwrc_resource_t *resource )
{
	uint8_t utf8_name[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_resource_get_utf8_name(
	          resource,
	          utf8_name,
	          32,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

/* TODO compare name
 */

	/* Test error cases
	 */
	result = libwrc_resource_get_utf8_name(
	          NULL,
	          utf8_name,
	          32,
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

	result = libwrc_resource_get_utf8_name(
	          resource,
	          NULL,
	          32,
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

	result = libwrc_resource_get_utf8_name(
	          resource,
	          utf8_name,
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

	result = libwrc_resource_get_utf8_name(
	          resource,
	          utf8_name,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libwrc_resource_get_utf16_name_size function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_get_utf16_name_size(
     libwrc_resource_t *resource )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	size_t utf16_name_size   = 0;

	/* Test regular cases
	 */
	result = libwrc_resource_get_utf16_name_size(
	          resource,
	          &utf16_name_size,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_EQUAL_SIZE(
	 "utf16_name_size",
	 utf16_name_size,
	 (size_t) 5 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_resource_get_utf16_name_size(
	          NULL,
	          &utf16_name_size,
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

	result = libwrc_resource_get_utf16_name_size(
	          resource,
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

/* Tests the libwrc_resource_get_utf16_name function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_get_utf16_name(
     libwrc_resource_t *resource )
{
	uint16_t utf16_name[ 32 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_resource_get_utf16_name(
	          resource,
	          utf16_name,
	          32,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

/* TODO compare name
 */

	/* Test error cases
	 */
	result = libwrc_resource_get_utf16_name(
	          NULL,
	          utf16_name,
	          32,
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

	result = libwrc_resource_get_utf16_name(
	          resource,
	          NULL,
	          32,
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

	result = libwrc_resource_get_utf16_name(
	          resource,
	          utf16_name,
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

	result = libwrc_resource_get_utf16_name(
	          resource,
	          utf16_name,
	          (size_t) SSIZE_MAX + 1,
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

/* Tests the libwrc_resource_get_type function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_get_type(
     libwrc_resource_t *resource )
{
	libcerror_error_t *error = NULL;
	int result               = 0;
	int type                 = 0;

	/* Test regular cases
	 */
	result = libwrc_resource_get_type(
	          resource,
	          &type,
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
	result = libwrc_resource_get_type(
	          NULL,
	          &type,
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

	result = libwrc_resource_get_type(
	          resource,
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

/* Tests the libwrc_resource_get_number_of_items function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_get_number_of_items(
     libwrc_resource_t *resource )
{
	libcerror_error_t *error = NULL;
	int number_of_items      = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libwrc_resource_get_number_of_items(
	          resource,
	          &number_of_items,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "number_of_items",
	 number_of_items,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_resource_get_number_of_items(
	          NULL,
	          &number_of_items,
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

	result = libwrc_resource_get_number_of_items(
	          resource,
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

/* Tests the libwrc_resource_get_item_by_index function
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_get_item_by_index(
     libwrc_resource_t *resource )
{
	libcerror_error_t *error              = NULL;
	libwrc_resource_item_t *resource_item = NULL;
	int result                            = 0;

	/* Test regular cases
	 */
	result = libwrc_resource_get_item_by_index(
	          resource,
	          0,
	          &resource_item,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource_item",
	 resource_item );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_resource_item_free(
	          &resource_item,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "resource_item",
	 resource_item );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libwrc_resource_get_item_by_index(
	          NULL,
	          0,
	          &resource_item,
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

	result = libwrc_resource_get_item_by_index(
	          resource,
	          -1,
	          &resource_item,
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

	result = libwrc_resource_get_item_by_index(
	          resource,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

/* Helper to test reading a specific resource type value via libwrc_resource
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_value_type(
     int resource_type,
     uint8_t *data,
     size_t data_size,
     int add_duplicate_sub_node )
{
	libbfio_handle_t *file_io_handle                  = NULL;
	libcdata_tree_node_t *leaf_node                   = NULL;
	libcdata_tree_node_t *resource_node               = NULL;
	libcdata_tree_node_t *sub_node                    = NULL;
	libcerror_error_t *error                          = NULL;
	libwrc_data_descriptor_t *data_descriptor         = NULL;
	libwrc_io_handle_t *io_handle                     = NULL;
	libwrc_resource_t *resource                       = NULL;
	libwrc_resource_node_entry_t *resource_node_entry = NULL;
	intptr_t *value                                   = NULL;
	int result                                        = 0;
	int sub_node_count                                = 1;
	int sub_node_index                                = 0;

	if( add_duplicate_sub_node != 0 )
	{
		sub_node_count = 2;
	}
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
	          data,
	          data_size,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_io_handle_initialize(
	          &io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	io_handle->virtual_address = 0;
	io_handle->stream_size     = (size64_t) data_size;

	/* Build resource_node -> sub_node(s) -> leaf_node with data_descriptor
	 */
	result = libwrc_resource_node_entry_initialize(
	          &resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource_node_entry",
	 resource_node_entry );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	resource_node_entry->type = resource_type;

	result = libcdata_tree_node_initialize(
	          &resource_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource_node",
	 resource_node );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_set_value(
	          resource_node,
	          (intptr_t *) resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	resource_node_entry = NULL;

	for( sub_node_index = 0;
	     sub_node_index < sub_node_count;
	     sub_node_index++ )
	{
		result = libwrc_resource_node_entry_initialize(
		          &resource_node_entry,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "resource_node_entry",
		 resource_node_entry );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		resource_node_entry->identifier = (uint32_t) ( sub_node_index + 1 );

		result = libcdata_tree_node_append_value(
		          resource_node,
		          (intptr_t *) resource_node_entry,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		resource_node_entry = NULL;

		result = libcdata_tree_node_get_sub_node_by_index(
		          resource_node,
		          sub_node_index,
		          &sub_node,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "sub_node",
		 sub_node );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libwrc_data_descriptor_initialize(
		          &data_descriptor,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "data_descriptor",
		 data_descriptor );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		data_descriptor->virtual_address = 0;
		data_descriptor->size            = (uint32_t) data_size;

		result = libwrc_resource_node_entry_initialize(
		          &resource_node_entry,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "resource_node_entry",
		 resource_node_entry );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		resource_node_entry->identifier      = 0x0409UL;
		resource_node_entry->data_descriptor = data_descriptor;
		data_descriptor                      = NULL;

		result = libcdata_tree_node_append_value(
		          sub_node,
		          (intptr_t *) resource_node_entry,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		resource_node_entry = NULL;
	}
	result = libwrc_resource_initialize(
	          &resource,
	          io_handle,
	          file_io_handle,
	          resource_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource",
	 resource );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test reading via libwrc_resource_get_value_by_language_identifier
	 */
	result = libwrc_resource_get_value_by_language_identifier(
	          resource,
	          resource_type,
	          0x0409UL,
	          0,
	          &value,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases on libwrc_resource_get_value_by_language_identifier
	 */
	result = libwrc_resource_get_value_by_language_identifier(
	          NULL,
	          resource_type,
	          0x0409UL,
	          0,
	          &value,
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

	result = libwrc_resource_get_value_by_language_identifier(
	          resource,
	          LIBWRC_RESOURCE_TYPE_UNDEFINED,
	          0x0409UL,
	          0,
	          &value,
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

	result = libwrc_resource_get_value_by_language_identifier(
	          resource,
	          resource_type,
	          0x9999UL,
	          0,
	          &value,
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

	result = libwrc_resource_get_value_by_language_identifier(
	          resource,
	          resource_type,
	          0x0409UL,
	          999,
	          &value,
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

	/* Test libwrc_resource_read_data_descriptor on the first leaf
	 */
	result = libcdata_tree_node_get_sub_node_by_index(
	          sub_node,
	          0,
	          &leaf_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_get_value(
	          leaf_node,
	          (intptr_t **) &resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_resource_read_data_descriptor(
	          (libwrc_internal_resource_t *) resource,
	          io_handle,
	          file_io_handle,
	          resource_node_entry->data_descriptor,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	resource_node_entry = NULL;

	/* Clean up
	 */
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

	result = libcdata_tree_node_free(
	          &resource_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_resource_node_entry_free,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "resource_node",
	 resource_node );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_io_handle_free(
	          &io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( resource != NULL )
	{
		libwrc_resource_free(
		 &resource,
		 NULL );
	}
	if( data_descriptor != NULL )
	{
		libwrc_data_descriptor_free(
		 &data_descriptor,
		 NULL );
	}
	if( resource_node_entry != NULL )
	{
		libwrc_resource_node_entry_free(
		 &resource_node_entry,
		 NULL );
	}
	if( resource_node != NULL )
	{
		libcdata_tree_node_free(
		 &resource_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_resource_node_entry_free,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libwrc_io_handle_free(
		 &io_handle,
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

/* Tests the libwrc_resource_read_value function across resource types and error cases
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_value(
     void )
{
	uint8_t invalid_data[ 4 ]                 = { 0x00, 0x00, 0x00, 0x00 };

	libbfio_handle_t *file_io_handle          = NULL;
	libcerror_error_t *error                  = NULL;
	libwrc_data_descriptor_t *data_descriptor = NULL;
	libwrc_io_handle_t *io_handle             = NULL;
	libwrc_language_entry_t *language_entry   = NULL;
	int result                                = 0;

	/* Test regular cases for all 5 resource value types
	 */
	result = wrc_test_resource_read_value_type(
	          LIBWRC_RESOURCE_TYPE_MANIFEST,
	          wrc_test_resource_manifest_data1,
	          381,
	          0 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = wrc_test_resource_read_value_type(
	          LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE,
	          wrc_test_resource_message_table_data1,
	          120,
	          0 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = wrc_test_resource_read_value_type(
	          LIBWRC_RESOURCE_TYPE_MUI,
	          wrc_test_resource_mui_data1,
	          232,
	          0 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = wrc_test_resource_read_value_type(
	          LIBWRC_RESOURCE_TYPE_STRING_TABLE,
	          wrc_test_resource_string_table_data1,
	          50,
	          1 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = wrc_test_resource_read_value_type(
	          LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION,
	          wrc_test_resource_version_data1,
	          764,
	          0 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases on libwrc_resource_read_value and libwrc_resource_read_data_descriptor
	 */
	result = libwrc_resource_read_value(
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

	result = libwrc_io_handle_initialize(
	          &io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_data_descriptor_initialize(
	          &data_descriptor,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          invalid_data,
	          4,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_language_entry_initialize(
	          &language_entry,
	          0x0409UL,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_mui_values_free,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_resource_read_data_descriptor(
	          NULL,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_resource_read_data_descriptor(
	          (libwrc_internal_resource_t *) 0x12345678UL,
	          NULL,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_resource_read_data_descriptor(
	          (libwrc_internal_resource_t *) 0x12345678UL,
	          io_handle,
	          file_io_handle,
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

	/* Size 0 out of bounds
	 */
	data_descriptor->size = 0;

	result = libwrc_resource_read_data_descriptor(
	          (libwrc_internal_resource_t *) 0x12345678UL,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* Test error cases on *_values_read functions
	 */
	result = libwrc_manifest_values_read(
	          NULL,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_manifest_values_read(
	          language_entry,
	          NULL,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_manifest_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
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

	result = libwrc_manifest_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_string_values_read(
	          NULL,
	          io_handle,
	          file_io_handle,
	          0,
	          data_descriptor,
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

	result = libwrc_string_values_read(
	          language_entry,
	          NULL,
	          file_io_handle,
	          0,
	          data_descriptor,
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

	result = libwrc_string_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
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

	result = libwrc_string_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          0,
	          data_descriptor,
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

	result = libwrc_message_table_values_read(
	          NULL,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_message_table_values_read(
	          language_entry,
	          NULL,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_message_table_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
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

	result = libwrc_message_table_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_mui_values_read(
	          NULL,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_mui_values_read(
	          language_entry,
	          NULL,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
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

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_version_values_read(
	          NULL,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_version_values_read(
	          language_entry,
	          NULL,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_version_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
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

	result = libwrc_version_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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
	result = libwrc_language_entry_free(
	          &language_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "language_entry",
	 language_entry );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_data_descriptor_free(
	          &data_descriptor,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "data_descriptor",
	 data_descriptor );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_io_handle_free(
	          &io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( language_entry != NULL )
	{
		libwrc_language_entry_free(
		 &language_entry,
		 NULL );
	}
	if( data_descriptor != NULL )
	{
		libwrc_data_descriptor_free(
		 &data_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libwrc_io_handle_free(
		 &io_handle,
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

/* Tests error cases of the internal *_values_read functions
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_values_errors(
     void )
{
	uint8_t error_data[ 232 ];
	uint8_t short_data[ 4 ] = { 0x00, 0x00, 0x00, 0x00 };

	libbfio_handle_t *file_io_handle          = NULL;
	libcerror_error_t *error                  = NULL;
	libwrc_data_descriptor_t *data_descriptor = NULL;
	libwrc_io_handle_t *io_handle             = NULL;
	libwrc_language_entry_t *language_entry   = NULL;
	int result                                = 0;

	/* Initialize test
	 */
	result = libwrc_io_handle_initialize(
	          &io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_data_descriptor_initialize(
	          &data_descriptor,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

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

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_memory_range_set(
	          file_io_handle,
	          short_data,
	          4,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_language_entry_initialize(
	          &language_entry,
	          0x0409UL,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_mui_values_free,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test short read errors across all *_values_read functions
	 */
	data_descriptor->virtual_address = 0;
	data_descriptor->size            = 64;

	result = libwrc_manifest_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_message_table_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	result = libwrc_string_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          1,
	          data_descriptor,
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

	result = libwrc_version_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* Test corrupt message table descriptors
	 */
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_set(
	     error_data,
	     0,
	     16 ) == NULL )
	{
		goto on_error;
	}
	error_data[ 0 ] = 10;

	result = libbfio_memory_range_set(
	          file_io_handle,
	          error_data,
	          16,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_descriptor->size = 16;

	result = libwrc_message_table_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* first_message_identifier > last_message_identifier
	 */
	error_data[ 0 ] = 1;
	error_data[ 4 ] = 2;
	error_data[ 8 ] = 1;

	result = libwrc_message_table_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* message_table_string_offset out of bounds
	 */
	error_data[ 4 ]  = 1;
	error_data[ 8 ]  = 1;
	error_data[ 12 ] = 0xff;

	result = libwrc_message_table_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* Test corrupt string table (string length exceeds remaining data)
	 */
	error_data[ 0 ] = 0xff;
	error_data[ 1 ] = 0x00;

	result = libwrc_string_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          1,
	          data_descriptor,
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

	/* Test corrupt MUI values data
	 */
	result = libbfio_handle_close(
	          file_io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	if( memory_copy(
	     error_data,
	     wrc_test_resource_mui_data1,
	     232 ) == NULL )
	{
		goto on_error;
	}
	result = libbfio_memory_range_set(
	          file_io_handle,
	          error_data,
	          232,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libbfio_handle_open(
	          file_io_handle,
	          LIBBFIO_OPEN_READ,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_descriptor->size = 232;

	/* Invalid signature
	 */
	error_data[ 0 ] = 0x00;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* Declared data size exceeds resource data size
	 */
	error_data[ 0 ] = wrc_test_resource_mui_data1[ 0 ];
	error_data[ 4 ] = 0xff;
	error_data[ 5 ] = 0x0f;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* main_name offset / size out of bounds
	 */
	if( memory_copy(
	     error_data,
	     wrc_test_resource_mui_data1,
	     232 ) == NULL )
	{
		goto on_error;
	}
	error_data[ 0x54 ] = 0x10;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	error_data[ 0x54 ] = 0x88;
	error_data[ 0x58 ] = 0xff;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* main_id offset / size out of bounds
	 */
	if( memory_copy(
	     error_data,
	     wrc_test_resource_mui_data1,
	     232 ) == NULL )
	{
		goto on_error;
	}
	error_data[ 0x5c ] = 0x10;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	error_data[ 0x5c ] = 0xa8;
	error_data[ 0x60 ] = 0xff;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* mui_name offset / size out of bounds
	 */
	if( memory_copy(
	     error_data,
	     wrc_test_resource_mui_data1,
	     232 ) == NULL )
	{
		goto on_error;
	}
	error_data[ 0x64 ] = 0x10;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	error_data[ 0x64 ] = 0xb8;
	error_data[ 0x68 ] = 0xff;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* mui_id offset / size out of bounds
	 */
	if( memory_copy(
	     error_data,
	     wrc_test_resource_mui_data1,
	     232 ) == NULL )
	{
		goto on_error;
	}
	error_data[ 0x6c ] = 0x10;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	error_data[ 0x6c ] = 0xd0;
	error_data[ 0x70 ] = 0xff;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	/* fallback_language offset / size out of bounds
	 */
	if( memory_copy(
	     error_data,
	     wrc_test_resource_mui_data1,
	     232 ) == NULL )
	{
		goto on_error;
	}
	error_data[ 0x7c ] = 0x10;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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

	error_data[ 0x7c ] = 0xd8;
	error_data[ 0x80 ] = 0xff;

	result = libwrc_mui_values_read(
	          language_entry,
	          io_handle,
	          file_io_handle,
	          data_descriptor,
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
	result = libwrc_language_entry_free(
	          &language_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "language_entry",
	 language_entry );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_data_descriptor_free(
	          &data_descriptor,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "data_descriptor",
	 data_descriptor );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_io_handle_free(
	          &io_handle,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( language_entry != NULL )
	{
		libwrc_language_entry_free(
		 &language_entry,
		 NULL );
	}
	if( data_descriptor != NULL )
	{
		libwrc_data_descriptor_free(
		 &data_descriptor,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libwrc_io_handle_free(
		 &io_handle,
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

/* The objects needed to read a resource value from data
 */
typedef struct wrc_test_resource_fixture wrc_test_resource_fixture_t;

struct wrc_test_resource_fixture
{
	libbfio_handle_t *file_io_handle;
	libwrc_io_handle_t *io_handle;
	libcdata_tree_node_t *resource_node;
	libwrc_resource_t *resource;

	/* The sub node and leaf node of the resource node
	 */
	libcdata_tree_node_t *sub_node;
	libcdata_tree_node_t *leaf_node;
};

/* Closes a resource fixture
 */
void wrc_test_resource_fixture_close(
      wrc_test_resource_fixture_t *fixture )
{
	if( fixture->resource != NULL )
	{
		libwrc_resource_free(
		 &( fixture->resource ),
		 NULL );
	}
	if( fixture->resource_node != NULL )
	{
		libcdata_tree_node_free(
		 &( fixture->resource_node ),
		 (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_resource_node_entry_free,
		 NULL );
	}
	if( fixture->io_handle != NULL )
	{
		libwrc_io_handle_free(
		 &( fixture->io_handle ),
		 NULL );
	}
	if( fixture->file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &( fixture->file_io_handle ),
		 NULL );
	}
}

/* Appends a node with a resource node entry to a parent node or creates a root node
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_fixture_append_node(
     libcdata_tree_node_t *parent_node,
     libcdata_tree_node_t **node,
     int resource_type,
     uint32_t identifier )
{
	libwrc_resource_node_entry_t *resource_node_entry = NULL;

	if( libwrc_resource_node_entry_initialize(
	     &resource_node_entry,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	resource_node_entry->type       = resource_type;
	resource_node_entry->identifier = identifier;

	if( libcdata_tree_node_initialize(
	     node,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	if( libcdata_tree_node_set_value(
	     *node,
	     (intptr_t *) resource_node_entry,
	     NULL ) != 1 )
	{
		libcdata_tree_node_free(
		 node,
		 NULL,
		 NULL );

		goto on_error;
	}
	resource_node_entry = NULL;

	if( parent_node != NULL )
	{
		if( libcdata_tree_node_append_node(
		     parent_node,
		     *node,
		     NULL ) != 1 )
		{
			libcdata_tree_node_free(
			 node,
			 (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_resource_node_entry_free,
			 NULL );

			goto on_error;
		}
	}
	return( 1 );

on_error:
	if( resource_node_entry != NULL )
	{
		libwrc_resource_node_entry_free(
		 &resource_node_entry,
		 NULL );
	}
	return( 0 );
}

/* Opens a resource fixture for a resource type with a single language (0x0409) value
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_fixture_open(
     wrc_test_resource_fixture_t *fixture,
     int resource_type,
     uint8_t *data,
     size_t data_size )
{
	libwrc_resource_node_entry_t *leaf_entry = NULL;

	if( memory_set(
	     fixture,
	     0,
	     sizeof( wrc_test_resource_fixture_t ) ) == NULL )
	{
		return( 0 );
	}
	if( ( libbfio_memory_range_initialize(
	       &( fixture->file_io_handle ),
	       NULL ) != 1 )
	 || ( libbfio_memory_range_set(
	       fixture->file_io_handle,
	       data,
	       data_size,
	       NULL ) != 1 )
	 || ( libbfio_handle_open(
	       fixture->file_io_handle,
	       LIBBFIO_OPEN_READ,
	       NULL ) != 1 )
	 || ( libwrc_io_handle_initialize(
	       &( fixture->io_handle ),
	       NULL ) != 1 ) )
	{
		goto on_error;
	}
	fixture->io_handle->virtual_address = 0;
	fixture->io_handle->stream_size     = (size64_t) data_size;

	if( ( wrc_test_resource_fixture_append_node(
	       NULL,
	       &( fixture->resource_node ),
	       resource_type,
	       0 ) != 1 )
	 || ( wrc_test_resource_fixture_append_node(
	       fixture->resource_node,
	       &( fixture->sub_node ),
	       0,
	       1 ) != 1 )
	 || ( wrc_test_resource_fixture_append_node(
	       fixture->sub_node,
	       &( fixture->leaf_node ),
	       0,
	       0x0409UL ) != 1 )
	 || ( libcdata_tree_node_get_value(
	       fixture->leaf_node,
	       (intptr_t **) &leaf_entry,
	       NULL ) != 1 )
	 || ( libwrc_data_descriptor_initialize(
	       &( leaf_entry->data_descriptor ),
	       NULL ) != 1 ) )
	{
		goto on_error;
	}
	leaf_entry->data_descriptor->size = (uint32_t) data_size;

	if( libwrc_resource_initialize(
	     &( fixture->resource ),
	     fixture->io_handle,
	     fixture->file_io_handle,
	     fixture->resource_node,
	     NULL ) != 1 )
	{
		goto on_error;
	}
	return( 1 );

on_error:
	wrc_test_resource_fixture_close(
	 fixture );

	return( 0 );
}

/* Reads the resource value and checks the result
 * A value must only be set if the read was successful
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_fixture_read_value(
     wrc_test_resource_fixture_t *fixture,
     int expected_result )
{
	libcerror_error_t *error                      = NULL;
	libwrc_internal_resource_t *internal_resource = NULL;
	int result                                    = 0;

	internal_resource = (libwrc_internal_resource_t *) fixture->resource;

	result = libwrc_resource_read_value(
	          internal_resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 expected_result );

	if( expected_result == 1 )
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "internal_resource->value",
		 internal_resource->value );

		WRC_TEST_ASSERT_IS_NULL(
		 "error",
		 error );

		result = libwrc_language_table_free(
		          (libwrc_language_table_t **) &( internal_resource->value ),
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
	else
	{
		WRC_TEST_ASSERT_IS_NULL(
		 "internal_resource->value",
		 internal_resource->value );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#if defined( HAVE_WRC_TEST_MEMORY )

/* Reads the resource value with a memory function failing at every possible call
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_fixture_read_value_memory_failures(
     wrc_test_resource_fixture_t *fixture,
     int *attempts_before_fail )
{
	libwrc_internal_resource_t *internal_resource = NULL;
	libcerror_error_t *error                      = NULL;
	int result                                    = 0;
	int test_number                               = 0;

	internal_resource = (libwrc_internal_resource_t *) fixture->resource;

	for( test_number = 0;
	     test_number < 1000;
	     test_number++ )
	{
		*attempts_before_fail = test_number;

		result = libwrc_resource_read_value(
		          internal_resource,
		          &error );

		if( *attempts_before_fail != -1 )
		{
			/* All calls of the memory function were successful
			 */
			*attempts_before_fail = -1;

			break;
		}
		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		WRC_TEST_ASSERT_IS_NULL(
		 "internal_resource->value",
		 internal_resource->value );

		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_LESS_THAN_INT(
	 "test_number",
	 test_number,
	 1000 );

	result = libwrc_language_table_free(
	          (libwrc_language_table_t **) &( internal_resource->value ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	*attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

/* Tests reading resource values with failing memory functions
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_value_memory(
     void )
{
	wrc_test_resource_fixture_t fixture;

	struct
	{
		int resource_type;
		uint8_t *data;
		size_t data_size;
	}
	values[ 6 ] = {
		{ LIBWRC_RESOURCE_TYPE_STRING_TABLE, wrc_test_resource_string_table_data1, 50 },
		{ LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE, wrc_test_resource_message_table_data1, 120 },
		{ LIBWRC_RESOURCE_TYPE_MANIFEST, wrc_test_resource_manifest_data1, 381 },
		{ LIBWRC_RESOURCE_TYPE_MUI, wrc_test_resource_mui_data1, 232 },
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data1, 764 },
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256 } };

	int value_index = 0;

	for( value_index = 0;
	     value_index < 6;
	     value_index++ )
	{
		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_open(
		  &fixture,
		  values[ value_index ].resource_type,
		  values[ value_index ].data,
		  values[ value_index ].data_size ),
		 1 );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_read_value(
		  &fixture,
		  1 ),
		 1 );

#if defined( HAVE_WRC_TEST_MEMORY )

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_read_value_memory_failures(
		  &fixture,
		  &wrc_test_malloc_attempts_before_fail ),
		 1 );

#if defined( OPTIMIZATION_DISABLED )

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_read_value_memory_failures(
		  &fixture,
		  &wrc_test_memcpy_attempts_before_fail ),
		 1 );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_read_value_memory_failures(
		  &fixture,
		  &wrc_test_memset_attempts_before_fail ),
		 1 );

#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

		wrc_test_resource_fixture_close(
		 &fixture );
	}
	return( 1 );

on_error:
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

/* Tests reading resource values from damaged data
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_value_damaged_data(
     void )
{
	uint8_t data[ 764 ];

	wrc_test_resource_fixture_t fixture = { NULL, NULL, NULL, NULL, NULL, NULL };

	/* Every entry sets the byte at offset to byte_value, which must make reading fail
	 */
	struct
	{
		int resource_type;
		uint8_t *data;
		size_t data_size;
		size_t offset;
		uint8_t byte_value;
	}
	damages[ 13 ] = {
		/* Signature of the version information */
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256, 6, 'X' },
		/* Value data size of the version information exceeds the resource data */
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256, 3, 0xff },
		/* Size of the string file information, string table and string too small */
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256, 96, 4 },
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256, 136, 4 },
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256, 160, 4 },
		/* Size of the variable file information and variable too small */
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256, 180, 4 },
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256, 212, 4 },
		/* Last message identifier smaller than the first */
		{ LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE, wrc_test_resource_message_table_data1, 120, 8, 0 },
		/* Message string offset out of bounds */
		{ LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE, wrc_test_resource_message_table_data1, 120, 13, 0xff },
		/* Number of message entry descriptors exceeds the resource data */
		{ LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE, wrc_test_resource_message_table_data1, 120, 1, 0xff },
		/* Number of characters of a string exceeds the resource data */
		{ LIBWRC_RESOURCE_TYPE_STRING_TABLE, wrc_test_resource_string_table_data1, 50, 17, 0xff },
		/* Language data offset and size out of bounds */
		{ LIBWRC_RESOURCE_TYPE_MUI, wrc_test_resource_mui_data1, 232, 0x7c, 0x10 },
		{ LIBWRC_RESOURCE_TYPE_MUI, wrc_test_resource_mui_data1, 232, 0x80, 0xff } };

	int damage_index = 0;

	for( damage_index = 0;
	     damage_index < 13;
	     damage_index++ )
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 memory_copy(
		  data,
		  damages[ damage_index ].data,
		  damages[ damage_index ].data_size ) );

		data[ damages[ damage_index ].offset ] = damages[ damage_index ].byte_value;

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_open(
		  &fixture,
		  damages[ damage_index ].resource_type,
		  data,
		  damages[ damage_index ].data_size ),
		 1 );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_read_value(
		  &fixture,
		  -1 ),
		 1 );

		wrc_test_resource_fixture_close(
		 &fixture );
	}
	return( 1 );

on_error:
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

/* Tests reading truncated MUI resource data
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_value_truncated_mui_data(
     void )
{
	uint8_t data[ 232 ];

	wrc_test_resource_fixture_t fixture = { NULL, NULL, NULL, NULL, NULL, NULL };

	size_t data_size = 0;

	/* The MUI header is 132 bytes and the last value of the MUI data ends at offset 228
	 */
	for( data_size = 132;
	     data_size < 228;
	     data_size++ )
	{
		WRC_TEST_ASSERT_IS_NOT_NULL(
		 "data",
		 memory_copy(
		  data,
		  wrc_test_resource_mui_data1,
		  232 ) );

		/* Set the MUI data size to the truncated size
		 */
		data[ 4 ] = (uint8_t) data_size;

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_open(
		  &fixture,
		  LIBWRC_RESOURCE_TYPE_MUI,
		  data,
		  data_size ),
		 1 );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 wrc_test_resource_fixture_read_value(
		  &fixture,
		  -1 ),
		 1 );

		wrc_test_resource_fixture_close(
		 &fixture );
	}
	return( 1 );

on_error:
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

/* Frees a value but returns an error
 * Returns -1
 */
int wrc_test_resource_free_value_with_error(
     intptr_t **value,
     libcerror_error_t **error WRC_TEST_ATTRIBUTE_UNUSED )
{
	WRC_TEST_UNREFERENCED_PARAMETER( error )

	*value = NULL;

	return( -1 );
}

/* Tests the libwrc_resource functions with an incomplete or damaged resource node tree
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_damaged_tree(
     void )
{
	wrc_test_resource_fixture_t fixture;

	libcdata_tree_node_t *second_node             = NULL;
	libcerror_error_t *error                      = NULL;
	libwrc_internal_resource_t *internal_resource = NULL;
	libwrc_resource_node_entry_t *leaf_entry      = NULL;
	libwrc_resource_node_entry_t *root_entry      = NULL;
	libwrc_resource_node_entry_t *sub_entry       = NULL;
	libwrc_data_descriptor_t *data_descriptor     = NULL;
	intptr_t *value                               = NULL;
	int result                                    = 0;

	/* Initialize test
	 */
	result = wrc_test_resource_fixture_open(
	          &fixture,
	          LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE,
	          wrc_test_resource_message_table_data1,
	          120 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_resource = (libwrc_internal_resource_t *) fixture.resource;

	result = libcdata_tree_node_get_value(
	          fixture.sub_node,
	          (intptr_t **) &sub_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_get_value(
	          fixture.leaf_node,
	          (intptr_t **) &leaf_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing data descriptor
	 */
	data_descriptor             = leaf_entry->data_descriptor;
	leaf_entry->data_descriptor = NULL;

	result = wrc_test_resource_fixture_read_value(
	          &fixture,
	          -1 );

	leaf_entry->data_descriptor = data_descriptor;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Missing leaf node and sub node entries
	 */
	result = libcdata_tree_node_set_value(
	          fixture.leaf_node,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = wrc_test_resource_fixture_read_value(
	          &fixture,
	          -1 );

	libcdata_tree_node_set_value(
	 fixture.leaf_node,
	 (intptr_t *) leaf_entry,
	 NULL );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          fixture.sub_node,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = wrc_test_resource_fixture_read_value(
	          &fixture,
	          -1 );

	libcdata_tree_node_set_value(
	 fixture.sub_node,
	 (intptr_t *) sub_entry,
	 NULL );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* A message table with more than 1 sub node
	 */
	result = wrc_test_resource_fixture_append_node(
	          fixture.resource_node,
	          &second_node,
	          0,
	          2 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = wrc_test_resource_fixture_read_value(
	          &fixture,
	          -1 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Unsupported resource type
	 */
	internal_resource->resource_node_entry->type = 0;

#if !defined( HAVE_DEBUG_OUTPUT )

	result = wrc_test_resource_fixture_read_value(
	          &fixture,
	          -1 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* !defined( HAVE_DEBUG_OUTPUT ) */

	internal_resource->resource_node_entry->type = LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE;

	/* A value that cannot be freed
	 */
	internal_resource->value      = (intptr_t *) &result;
	internal_resource->free_value = &wrc_test_resource_free_value_with_error;

	result = libwrc_resource_free(
	          &( fixture.resource ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "fixture.resource",
	 fixture.resource );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Missing resource node and resource node entry
	 */
	result = libwrc_resource_initialize(
	          &( fixture.resource ),
	          fixture.io_handle,
	          fixture.file_io_handle,
	          fixture.resource_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_resource = (libwrc_internal_resource_t *) fixture.resource;

	internal_resource->resource_node = NULL;

	result = wrc_test_resource_fixture_read_value(
	          &fixture,
	          -1 );

	internal_resource->resource_node = fixture.resource_node;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	root_entry                             = internal_resource->resource_node_entry;
	internal_resource->resource_node_entry = NULL;

	result = wrc_test_resource_fixture_read_value(
	          &fixture,
	          -1 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libwrc_resource_get_value_by_language_identifier(
	          fixture.resource,
	          LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE,
	          0x0409UL,
	          0,
	          &value,
	          &error );

	internal_resource->resource_node_entry = root_entry;

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* A value that cannot be read
	 */
	result = libwrc_resource_get_value_by_language_identifier(
	          fixture.resource,
	          LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE,
	          0x0409UL,
	          0,
	          &value,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* A resource node without an entry
	 */
	result = libwrc_resource_free(
	          &( fixture.resource ),
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_get_value(
	          fixture.resource_node,
	          (intptr_t **) &root_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcdata_tree_node_set_value(
	          fixture.resource_node,
	          NULL,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libwrc_resource_initialize(
	          &( fixture.resource ),
	          fixture.io_handle,
	          fixture.file_io_handle,
	          fixture.resource_node,
	          &error );

	libcdata_tree_node_set_value(
	 fixture.resource_node,
	 (intptr_t *) root_entry,
	 NULL );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "fixture.resource",
	 fixture.resource );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	wrc_test_resource_fixture_close(
	 &fixture );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

/* Tests the libwrc_resource_read_data_descriptor function with failures
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_data_descriptor_failures(
     void )
{
	wrc_test_resource_fixture_t fixture;

	libcerror_error_t *error                      = NULL;
	libwrc_internal_resource_t *internal_resource = NULL;
	libwrc_resource_node_entry_t *leaf_entry      = NULL;
	int result                                    = 0;

	/* Initialize test
	 */
	result = wrc_test_resource_fixture_open(
	          &fixture,
	          LIBWRC_RESOURCE_TYPE_MANIFEST,
	          wrc_test_resource_manifest_data1,
	          381 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_resource = (libwrc_internal_resource_t *) fixture.resource;

	result = libcdata_tree_node_get_value(
	          fixture.leaf_node,
	          (intptr_t **) &leaf_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_WRC_TEST_MEMORY )

	wrc_test_malloc_attempts_before_fail = 0;

	result = libwrc_resource_read_data_descriptor(
	          internal_resource,
	          fixture.io_handle,
	          fixture.file_io_handle,
	          leaf_entry->data_descriptor,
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

	/* Data size exceeds the available data
	 */
	leaf_entry->data_descriptor->size = 382;

	result = libwrc_resource_read_data_descriptor(
	          internal_resource,
	          fixture.io_handle,
	          fixture.file_io_handle,
	          leaf_entry->data_descriptor,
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

	wrc_test_resource_fixture_close(
	 &fixture );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

/* Tests the version information and MUI values that are read
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_value_contents(
     void )
{
	wrc_test_resource_fixture_t fixture;

	struct
	{
		int resource_type;
		uint8_t *data;
		size_t data_size;
	}
	values[ 2 ] = {
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data2, 256 },
		{ LIBWRC_RESOURCE_TYPE_MUI, wrc_test_resource_mui_data1, 232 } };

	intptr_t *value                         = NULL;
	libcerror_error_t *error                = NULL;
	libwrc_language_entry_t *language_entry = NULL;
	libwrc_mui_values_t *mui_values         = NULL;
	libwrc_version_values_t *version_values = NULL;
	int result                              = 0;
	int value_index                         = 0;

	for( value_index = 0;
	     value_index < 2;
	     value_index++ )
	{
		result = wrc_test_resource_fixture_open(
		          &fixture,
		          values[ value_index ].resource_type,
		          values[ value_index ].data,
		          values[ value_index ].data_size );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libwrc_resource_read_value(
		          (libwrc_internal_resource_t *) fixture.resource,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libwrc_language_table_get_entry_by_identifier(
		          (libwrc_language_table_t *) ( (libwrc_internal_resource_t *) fixture.resource )->value,
		          0x0409UL,
		          &language_entry,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libwrc_language_entry_get_value_by_index(
		          language_entry,
		          0,
		          &value,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		if( values[ value_index ].resource_type == LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION )
		{
			version_values = (libwrc_version_values_t *) value;

			WRC_TEST_ASSERT_EQUAL_UINT64(
			 "version_values->file_version",
			 version_values->file_version,
			 (uint64_t) 0x0001000200030004ULL );

			WRC_TEST_ASSERT_EQUAL_UINT64(
			 "version_values->product_version",
			 version_values->product_version,
			 (uint64_t) 0x0005000600070008ULL );
		}
		else
		{
			mui_values = (libwrc_mui_values_t *) value;

			WRC_TEST_ASSERT_EQUAL_UINT32(
			 "mui_values->file_type",
			 mui_values->file_type,
			 (uint32_t) 0x00000011UL );

			WRC_TEST_ASSERT_EQUAL_SIZE(
			 "mui_values->main_name_size",
			 mui_values->main_name_size,
			 (size_t) 42 );

			WRC_TEST_ASSERT_EQUAL_SIZE(
			 "mui_values->mui_name_size",
			 mui_values->mui_name_size,
			 (size_t) 14 );

			WRC_TEST_ASSERT_EQUAL_SIZE(
			 "mui_values->language_size",
			 mui_values->language_size,
			 (size_t) 12 );

			/* The main name, MUI name and language are stored at offsets 136, 192 and 216
			 */
			result = memory_compare(
			          mui_values->main_name,
			          &( wrc_test_resource_mui_data1[ 136 ] ),
			          42 );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = memory_compare(
			          mui_values->mui_name,
			          &( wrc_test_resource_mui_data1[ 192 ] ),
			          14 );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );

			result = memory_compare(
			          mui_values->language,
			          &( wrc_test_resource_mui_data1[ 216 ] ),
			          12 );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 0 );
		}
		wrc_test_resource_fixture_close(
		 &fixture );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

/* Tests reading a UTF-16 and a byte stream message
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_value_message_strings(
     void )
{
	uint8_t utf8_string[ 16 ];

	wrc_test_resource_fixture_t fixture;

	libcerror_error_t *error                      = NULL;
	libfvalue_value_t *message_value              = NULL;
	libwrc_internal_resource_t *internal_resource = NULL;
	libwrc_language_entry_t *language_entry       = NULL;
	const char *expected_string                   = NULL;
	int result                                    = 0;
	int value_index                               = 0;

	/* Initialize test
	 */
	result = wrc_test_resource_fixture_open(
	          &fixture,
	          LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE,
	          wrc_test_resource_message_table_data2,
	          36 );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	internal_resource = (libwrc_internal_resource_t *) fixture.resource;

	result = libwrc_resource_read_value(
	          internal_resource,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_language_table_get_entry_by_identifier(
	          (libwrc_language_table_t *) internal_resource->value,
	          0x0409UL,
	          &language_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* The first message is "Hi" in UTF-16 and the second "ab" in a byte stream
	 * both with trailing 0-byte values
	 */
	for( value_index = 0;
	     value_index < 2;
	     value_index++ )
	{
		result = libwrc_language_entry_get_value_by_index(
		          language_entry,
		          value_index,
		          (intptr_t **) &message_value,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libfvalue_value_copy_to_utf8_string(
		          message_value,
		          0,
		          utf8_string,
		          16,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		expected_string = ( value_index == 0 ) ? "Hi" : "ab";

		WRC_TEST_ASSERT_EQUAL_UINT8(
		 "utf8_string[ 0 ]",
		 utf8_string[ 0 ],
		 (uint8_t) expected_string[ 0 ] );

		WRC_TEST_ASSERT_EQUAL_UINT8(
		 "utf8_string[ 1 ]",
		 utf8_string[ 1 ],
		 (uint8_t) expected_string[ 1 ] );

		WRC_TEST_ASSERT_EQUAL_UINT8(
		 "utf8_string[ 2 ]",
		 utf8_string[ 2 ],
		 0 );
	}
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

#if defined( HAVE_WRC_TEST_MEMORY )

/* Tests reading a value when the languages array cannot be resized
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_value_many_languages(
     void )
{
	wrc_test_resource_fixture_t fixture;

	struct
	{
		int resource_type;
		uint8_t *data;
		size_t data_size;
	}
	values[ 2 ] = {
		{ LIBWRC_RESOURCE_TYPE_STRING_TABLE, wrc_test_resource_string_table_data1, 50 },
		{ LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE, wrc_test_resource_message_table_data1, 120 } };

	libcdata_tree_node_t *leaf_node               = NULL;
	libwrc_resource_node_entry_t *leaf_entry      = NULL;
	libcerror_error_t *error                      = NULL;
	libwrc_internal_resource_t *internal_resource = NULL;
	int language_index                            = 0;
	int result                                    = 0;
	int value_index                               = 0;

	for( value_index = 0;
	     value_index < 2;
	     value_index++ )
	{
		result = wrc_test_resource_fixture_open(
		          &fixture,
		          values[ value_index ].resource_type,
		          values[ value_index ].data,
		          values[ value_index ].data_size );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* The languages array has room for 16 entries before it is resized
		 */
		for( language_index = 1;
		     language_index < 17;
		     language_index++ )
		{
			leaf_node = NULL;

			result = wrc_test_resource_fixture_append_node(
			          fixture.sub_node,
			          &leaf_node,
			          0,
			          0x0409UL + language_index );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libcdata_tree_node_get_value(
			          leaf_node,
			          (intptr_t **) &leaf_entry,
			          NULL );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			result = libwrc_data_descriptor_initialize(
			          &( leaf_entry->data_descriptor ),
			          NULL );

			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 1 );

			leaf_entry->data_descriptor->size = (uint32_t) values[ value_index ].data_size;
		}
		internal_resource = (libwrc_internal_resource_t *) fixture.resource;

		wrc_test_realloc_attempts_before_fail = 0;

		result = libwrc_resource_read_value(
		          internal_resource,
		          &error );

		if( wrc_test_realloc_attempts_before_fail != -1 )
		{
			wrc_test_realloc_attempts_before_fail = -1;

			libwrc_language_table_free(
			 (libwrc_language_table_t **) &( internal_resource->value ),
			 NULL );
		}
		else
		{
			WRC_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			WRC_TEST_ASSERT_IS_NULL(
			 "internal_resource->value",
			 internal_resource->value );

			WRC_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
		wrc_test_resource_fixture_close(
		 &fixture );
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

/* Reads a value of a specific resource type into a language entry
 * Returns 1 if successful or -1 on error
 */
int wrc_test_resource_read_language_value(
     wrc_test_resource_fixture_t *fixture,
     libwrc_language_entry_t *language_entry,
     int resource_type,
     libcerror_error_t **error )
{
	libwrc_resource_node_entry_t *leaf_entry = NULL;

	if( libcdata_tree_node_get_value(
	     fixture->leaf_node,
	     (intptr_t **) &leaf_entry,
	     error ) != 1 )
	{
		return( -1 );
	}
	switch( resource_type )
	{
		case LIBWRC_RESOURCE_TYPE_STRING_TABLE:
			return( libwrc_string_values_read(
			         language_entry,
			         fixture->io_handle,
			         fixture->file_io_handle,
			         0,
			         leaf_entry->data_descriptor,
			         error ) );

		case LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE:
			return( libwrc_message_table_values_read(
			         language_entry,
			         fixture->io_handle,
			         fixture->file_io_handle,
			         leaf_entry->data_descriptor,
			         error ) );

		case LIBWRC_RESOURCE_TYPE_MANIFEST:
			return( libwrc_manifest_values_read(
			         language_entry,
			         fixture->io_handle,
			         fixture->file_io_handle,
			         leaf_entry->data_descriptor,
			         error ) );

		case LIBWRC_RESOURCE_TYPE_MUI:
			return( libwrc_mui_values_read(
			         language_entry,
			         fixture->io_handle,
			         fixture->file_io_handle,
			         leaf_entry->data_descriptor,
			         error ) );

		case LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION:
			return( libwrc_version_values_read(
			         language_entry,
			         fixture->io_handle,
			         fixture->file_io_handle,
			         leaf_entry->data_descriptor,
			         error ) );
	}
	return( -1 );
}

/* Tests reading values when the values array of a language entry cannot be resized
 * Returns 1 if successful or 0 if not
 */
int wrc_test_resource_read_values_append_failure(
     void )
{
	wrc_test_resource_fixture_t fixture;

	struct
	{
		int resource_type;
		uint8_t *data;
		size_t data_size;
		int (*free_value)(intptr_t **, libcerror_error_t **);
	}
	values[ 5 ] = {
		{ LIBWRC_RESOURCE_TYPE_STRING_TABLE, wrc_test_resource_string_table_data1, 50,
		  (int (*)(intptr_t **, libcerror_error_t **)) &libfvalue_value_free },
		{ LIBWRC_RESOURCE_TYPE_MESSAGE_TABLE, wrc_test_resource_message_table_data1, 120,
		  (int (*)(intptr_t **, libcerror_error_t **)) &libfvalue_value_free },
		{ LIBWRC_RESOURCE_TYPE_MANIFEST, wrc_test_resource_manifest_data1, 381,
		  (int (*)(intptr_t **, libcerror_error_t **)) &libfvalue_value_free },
		{ LIBWRC_RESOURCE_TYPE_MUI, wrc_test_resource_mui_data1, 232,
		  (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_mui_values_free },
		{ LIBWRC_RESOURCE_TYPE_VERSION_INFORMATION, wrc_test_resource_version_data1, 764,
		  (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_version_values_free } };

	libcerror_error_t *error                = NULL;
	libwrc_language_entry_t *language_entry = NULL;
	int read_index                          = 0;
	int result                              = 0;
	int value_index                         = 0;

	for( value_index = 0;
	     value_index < 5;
	     value_index++ )
	{
		result = wrc_test_resource_fixture_open(
		          &fixture,
		          values[ value_index ].resource_type,
		          values[ value_index ].data,
		          values[ value_index ].data_size );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = libwrc_language_entry_initialize(
		          &language_entry,
		          0x0409UL,
		          values[ value_index ].free_value,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		/* Fill the values array until it has to be resized, which fails
		 */
		wrc_test_realloc_attempts_before_fail = 0;

		for( read_index = 0;
		     read_index < 32;
		     read_index++ )
		{
			result = wrc_test_resource_read_language_value(
			          &fixture,
			          language_entry,
			          values[ value_index ].resource_type,
			          &error );

			if( result != 1 )
			{
				break;
			}
		}
		if( wrc_test_realloc_attempts_before_fail != -1 )
		{
			wrc_test_realloc_attempts_before_fail = -1;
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
		result = libwrc_language_entry_free(
		          &language_entry,
		          &error );

		WRC_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		wrc_test_resource_fixture_close(
		 &fixture );
	}
	return( 1 );

on_error:
	wrc_test_realloc_attempts_before_fail = -1;

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( language_entry != NULL )
	{
		libwrc_language_entry_free(
		 &language_entry,
		 NULL );
	}
	wrc_test_resource_fixture_close(
	 &fixture );

	return( 0 );
}

#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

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
#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

	libcdata_tree_node_t *resource_node               = NULL;
	libcerror_error_t *error                          = NULL;
	libwrc_resource_t *resource                       = NULL;
	libwrc_resource_node_entry_t *resource_node_entry = NULL;
	int result                                        = 0;

#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

	WRC_TEST_UNREFERENCED_PARAMETER( argc )
	WRC_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )

	WRC_TEST_RUN(
	 "libwrc_resource_initialize",
	 wrc_test_resource_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

	WRC_TEST_RUN(
	 "libwrc_resource_free",
	 wrc_test_resource_free );

#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize resource for tests
	 */
	result = libwrc_resource_node_entry_initialize(
	          &resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource_node_entry",
	 resource_node_entry );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libwrc_resource_node_entry_set_name_string(
	          resource_node_entry,
	          (uint8_t *) "t\0e\0s\0t\0\0\0",
	          10,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_initialize(
	          &resource_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource_node",
	 resource_node );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_set_value(
	          resource_node,
	          (intptr_t *) resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	resource_node_entry = NULL;

	result = libwrc_resource_node_entry_initialize(
	          &resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource_node_entry",
	 resource_node_entry );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcdata_tree_node_append_value(
	          resource_node,
	          (intptr_t *) resource_node_entry,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	resource_node_entry = NULL;

	result = libwrc_resource_initialize(
	          &resource,
	          NULL,
	          NULL,
	          resource_node,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NOT_NULL(
	 "resource",
	 resource );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	WRC_TEST_RUN_WITH_ARGS(
	 "libwrc_resource_get_identifier",
	 wrc_test_resource_get_identifier,
	 resource );

	WRC_TEST_RUN_WITH_ARGS(
	 "libwrc_resource_get_utf8_name_size",
	 wrc_test_resource_get_utf8_name_size,
	 resource );

	WRC_TEST_RUN_WITH_ARGS(
	 "libwrc_resource_get_utf8_name",
	 wrc_test_resource_get_utf8_name,
	 resource );

	WRC_TEST_RUN_WITH_ARGS(
	 "libwrc_resource_get_utf16_name_size",
	 wrc_test_resource_get_utf16_name_size,
	 resource );

	WRC_TEST_RUN_WITH_ARGS(
	 "libwrc_resource_get_utf16_name",
	 wrc_test_resource_get_utf16_name,
	 resource );

	WRC_TEST_RUN_WITH_ARGS(
	 "libwrc_resource_get_type",
	 wrc_test_resource_get_type,
	 resource );

	WRC_TEST_RUN(
	 "libwrc_resource_read_value",
	 wrc_test_resource_read_value );

	WRC_TEST_RUN(
	 "libwrc_resource_read_values_errors",
	 wrc_test_resource_read_values_errors );

	WRC_TEST_RUN(
	 "libwrc_resource_read_value_memory",
	 wrc_test_resource_read_value_memory );

	WRC_TEST_RUN(
	 "libwrc_resource_read_value_damaged_data",
	 wrc_test_resource_read_value_damaged_data );

	WRC_TEST_RUN(
	 "libwrc_resource_read_value_truncated_mui_data",
	 wrc_test_resource_read_value_truncated_mui_data );

	WRC_TEST_RUN(
	 "libwrc_resource_damaged_tree",
	 wrc_test_resource_damaged_tree );

	WRC_TEST_RUN(
	 "libwrc_resource_read_data_descriptor_failures",
	 wrc_test_resource_read_data_descriptor_failures );

	WRC_TEST_RUN(
	 "libwrc_resource_read_value_contents",
	 wrc_test_resource_read_value_contents );

	WRC_TEST_RUN(
	 "libwrc_resource_read_value_message_strings",
	 wrc_test_resource_read_value_message_strings );

#if defined( HAVE_WRC_TEST_MEMORY )

	WRC_TEST_RUN(
	 "libwrc_resource_read_value_many_languages",
	 wrc_test_resource_read_value_many_languages );

	WRC_TEST_RUN(
	 "libwrc_resource_read_values_append_failure",
	 wrc_test_resource_read_values_append_failure );

#endif /* defined( HAVE_WRC_TEST_MEMORY ) */

	WRC_TEST_RUN_WITH_ARGS(
	 "libwrc_resource_get_number_of_items",
	 wrc_test_resource_get_number_of_items,
	 resource );

	WRC_TEST_RUN_WITH_ARGS(
	 "libwrc_resource_get_item_by_index",
	 wrc_test_resource_get_item_by_index,
	 resource );

	/* Clean up
	 */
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

	result = libcdata_tree_node_free(
	          &resource_node,
	          (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_resource_node_entry_free,
	          &error );

	WRC_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	WRC_TEST_ASSERT_IS_NULL(
	 "resource_node",
	 resource_node );

	WRC_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
#if defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT )
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( resource != NULL )
	{
		libwrc_resource_free(
		 &resource,
		 NULL );
	}
	if( resource_node != NULL )
	{
		libcdata_tree_node_free(
		 &resource_node,
		 (int (*)(intptr_t **, libcerror_error_t **)) &libwrc_resource_node_entry_free,
		 NULL );
	}
	if( resource_node_entry != NULL )
	{
		libwrc_resource_node_entry_free(
		 &resource_node_entry,
		 NULL );
	}
#endif /* defined( __GNUC__ ) && !defined( LIBWRC_DLL_IMPORT ) */

	return( EXIT_FAILURE );
}

