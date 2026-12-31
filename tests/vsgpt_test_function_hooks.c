/*
 * Function hooks for testing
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
#include <types.h>

#if defined( HAVE_SIGNAL_H )
#include <signal.h>
#endif

#if defined( HAVE_STDIO_H )
#include <stdio.h>
#endif

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )
#if !defined( __USE_GNU )
#define __USE_GNU
#define VSGPT_TEST_DEFINITION_GNU
#endif

#include <dlfcn.h>

#if defined( VSGPT_TEST_DEFINITION_GNU )
#undef __USE_GNU
#undef VSGPT_TEST_DEFINITION_GNU
#endif
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */

#include "vsgpt_test_function_hooks.h"

#if defined( VSGPT_TEST_FUNCTION_HOOKS )

#if defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ )

static int (*vsgpt_test_real_fclose)( FILE * ) = NULL;
int vsgpt_test_fclose_attempts_before_fail     = -1;

/* Custom fclose for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns 0 on success or EOF on error
 */
int fclose(
     FILE *stream )
{
	if( vsgpt_test_real_fclose == NULL )
	{
		vsgpt_test_real_fclose = dlsym(
		                          RTLD_NEXT,
		                          "fclose" );

		if( vsgpt_test_real_fclose == NULL )
		{
			return( EOF );
		}
	}
	if( vsgpt_test_fclose_attempts_before_fail == 0 )
	{
		vsgpt_test_fclose_attempts_before_fail = -1;

		return( EOF );
	}
	else if( vsgpt_test_fclose_attempts_before_fail > 0 )
	{
		vsgpt_test_fclose_attempts_before_fail--;
	}
	return( vsgpt_test_real_fclose(
	         stream ) );
}

#if defined( HAVE_SIGNAL_H )

/* The type of a signal handler function
 */
typedef void (*vsgpt_test_sighandler_t)( int );

static vsgpt_test_sighandler_t (*vsgpt_test_real_signal)( int, vsgpt_test_sighandler_t ) = NULL;
int vsgpt_test_signal_attempts_before_fail                                               = -1;

/* Custom signal for testing function error cases
 * Note this function might fail if compiled with optimization
 * Returns the previous handler on success or SIG_ERR on error
 */
vsgpt_test_sighandler_t signal(
                         int signum,
                         vsgpt_test_sighandler_t handler )
{
	if( vsgpt_test_real_signal == NULL )
	{
		vsgpt_test_real_signal = dlsym(
		                          RTLD_NEXT,
		                          "signal" );

		if( vsgpt_test_real_signal == NULL )
		{
			return( SIG_ERR );
		}
	}
	if( vsgpt_test_signal_attempts_before_fail == 0 )
	{
		vsgpt_test_signal_attempts_before_fail = -1;

		return( SIG_ERR );
	}
	else if( vsgpt_test_signal_attempts_before_fail > 0 )
	{
		vsgpt_test_signal_attempts_before_fail--;
	}
	return( vsgpt_test_real_signal(
	         signum,
	         handler ) );
}

#endif /* defined( HAVE_SIGNAL_H ) */
#endif /* defined( HAVE_GNU_DL_DLSYM ) && defined( __GNUC__ ) */
#endif /* defined( VSGPT_TEST_FUNCTION_HOOKS ) */
