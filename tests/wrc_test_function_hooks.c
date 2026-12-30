/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define WRC_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( WRC_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef WRC_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "wrc_test_function_hooks.h"

#if defined( WRC_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*wrc_test_sighandler_t)( int );

static wrc_test_sighandler_t (*wrc_test_real_signal)( int, wrc_test_sighandler_t ) = NULL;
int wrc_test_signal_attempts_before_fail                                           = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
wrc_test_sighandler_t signal(
                       int signum,
                       wrc_test_sighandler_t handler )
{
	if( wrc_test_real_signal == NULL )
	{
		wrc_test_real_signal = dlsym(
		                        RTLD_NEXT,
		                        "signal" );

		if( wrc_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( wrc_test_signal_attempts_before_fail == 0 )
	{
		wrc_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( wrc_test_signal_attempts_before_fail > 0 )
	{
		wrc_test_signal_attempts_before_fail--;
	}
	return( wrc_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( WRC_TEST_FUNCTION_HOOKS ) */
