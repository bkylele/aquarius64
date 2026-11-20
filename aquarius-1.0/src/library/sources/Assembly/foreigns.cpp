/*
 * library/sources/Assembly/foreigns.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#if SPARC
:- declare_foreign('! absolute_file_name'/2,
		   '_absoluteFileName').
:- declare_foreign('! at_end_of_file'/2,
		   '_atEndOfFile').
:- declare_foreign('! change_directory'/2,
		   '_changeDirectory').
:- declare_foreign('! clear_end_of_file'/1,
		   '_clearEndOfFile').
:- declare_foreign('! close_stream'/1,
		   '_closeStream').
:- declare_foreign('! error_stream'/1,
		   '_errorStream').
:- declare_foreign('! execute_sh_command'/2,
		   '_executeShCommand').
:- declare_foreign('! execute_shell_command'/2,
		   '_executeShellCommand').
:- declare_foreign('! file_name'/3,
		   '_fileName').
:- declare_foreign('! flush_stream'/1,
		   '_flushStream').
:- declare_foreign('! input_stream'/1,
		   '_inputStream').
:- declare_foreign('! is_present'/2,
		   '_isPresent').
:- declare_foreign('! is_readable'/2,
		   '_isReadable').
:- declare_foreign('! is_writable'/2,
		   '_isWritable').
:- declare_foreign('! null_device_name'/1,
		   '_nullDeviceName').
:- declare_foreign('! open_stream'/3,
		   '_openStream').
:- declare_foreign('! output_stream'/1,
		   '_outputStream').
:- declare_foreign('! prolog_arg_names'/1,
		   '_prologArgNames').
:- declare_foreign('! statistics'/5,
		   '_statistics').
:- declare_foreign('! terminal'/2,
		   '_terminal').
:- declare_foreign('! var_number'/2,
		   '_varNumber').

#endif

#if MC68020

:- declare_foreign('! absolute_file_name'/2,
		   '_absoluteFileName').
:- declare_foreign('! at_end_of_file'/2,
		   '_atEndOfFile').
:- declare_foreign('! change_directory'/2,
		   '_changeDirectory').
:- declare_foreign('! clear_end_of_file'/1,
		   '_clearEndOfFile').
:- declare_foreign('! close_stream'/1,
		   '_closeStream').
:- declare_foreign('! error_stream'/1,
		   '_errorStream').
:- declare_foreign('! execute_sh_command'/2,
		   '_executeShCommand').
:- declare_foreign('! execute_shell_command'/2,
		   '_executeShellCommand').
:- declare_foreign('! file_name'/3,
		   '_fileName').
:- declare_foreign('! flush_stream'/1,
		   '_flushStream').
:- declare_foreign('! input_stream'/1,
		   '_inputStream').
:- declare_foreign('! is_present'/2,
		   '_isPresent').
:- declare_foreign('! is_readable'/2,
		   '_isReadable').
:- declare_foreign('! is_writable'/2,
		   '_isWritable').
:- declare_foreign('! null_device_name'/1,
		   '_nullDeviceName').
:- declare_foreign('! open_stream'/3,
		   '_openStream').
:- declare_foreign('! output_stream'/1,
		   '_outputStream').
:- declare_foreign('! prolog_arg_names'/1,
		   '_prologArgNames').
:- declare_foreign('! statistics'/5,
		   '_statistics').
:- declare_foreign('! terminal'/2,
		   '_terminal').
:- declare_foreign('! var_number'/2,
		   '_varNumber').
#endif

#if MIPS
:- declare_foreign('! absolute_file_name'/2,
		   absoluteFileName).
:- declare_foreign('! at_end_of_file'/2,
		   atEndOfFile).
:- declare_foreign('! change_directory'/2,
		   changeDirectory).
:- declare_foreign('! clear_end_of_file'/1,
		   clearEndOfFile).
:- declare_foreign('! close_stream'/1,
		   closeStream).
:- declare_foreign('! error_stream'/1,
		   errorStream).
:- declare_foreign('! execute_sh_command'/2,
		   executeShCommand).
:- declare_foreign('! execute_shell_command'/2,
		   executeShellCommand).
:- declare_foreign('! file_name'/3,
		   fileName).
:- declare_foreign('! flush_stream'/1,
		   flushStream).
:- declare_foreign('! input_stream'/1,
		   inputStream).
:- declare_foreign('! is_present'/2,
		   isPresent).
:- declare_foreign('! is_readable'/2,
		   isReadable).
:- declare_foreign('! is_writable'/2,
		   isWritable).
:- declare_foreign('! null_device_name'/1,
		   nullDeviceName).
:- declare_foreign('! open_stream'/3,
		   openStream).
:- declare_foreign('! output_stream'/1,
		   outputStream).
:- declare_foreign('! prolog_arg_names'/1,
		   prologArgNames).
:- declare_foreign('! statistics'/5,
		   'statistics').
:- declare_foreign('! terminal'/2,
		   terminal).
:- declare_foreign('! var_number'/2,
		   varNumber).
#endif

#if PARISC

:- declare_foreign('! absolute_file_name'/2,
		   '_absoluteFileName').
:- declare_foreign('! at_end_of_file'/2,
		   '_atEndOfFile').
:- declare_foreign('! change_directory'/2,
		   '_changeDirectory').
:- declare_foreign('! clear_end_of_file'/1,
		   '_clearEndOfFile').
:- declare_foreign('! close_stream'/1,
		   '_closeStream').
:- declare_foreign('! error_stream'/1,
		   '_errorStream').
:- declare_foreign('! execute_sh_command'/2,
		   '_executeShCommand').
:- declare_foreign('! execute_shell_command'/2,
		   '_executeShellCommand').
:- declare_foreign('! file_name'/3,
		   '_fileName').
:- declare_foreign('! flush_stream'/1,
		   '_flushStream').
:- declare_foreign('! input_stream'/1,
		   '_inputStream').
:- declare_foreign('! is_present'/2,
		   '_isPresent').
:- declare_foreign('! is_readable'/2,
		   '_isReadable').
:- declare_foreign('! is_writable'/2,
		   '_isWritable').
:- declare_foreign('! null_device_name'/1,
		   '_nullDeviceName').
:- declare_foreign('! open_stream'/3,
		   '_openStream').
:- declare_foreign('! output_stream'/1,
		   '_outputStream').
:- declare_foreign('! prolog_arg_names'/1,
		   '_prologArgNames').
:- declare_foreign('! statistics'/5,
		   '_statistics').
:- declare_foreign('! terminal'/2,
		   '_terminal').
:- declare_foreign('! var_number'/2,
		   '_varNumber').
#endif

#if VLSI_BAM
/* Check to make sure this is correct.  These definitons were copied from the SPARC */
:- declare_foreign('! absolute_file_name'/2,
		   '_absoluteFileName').
:- declare_foreign('! at_end_of_file'/2,
		   '_atEndOfFile').
:- declare_foreign('! change_directory'/2,
		   '_changeDirectory').
:- declare_foreign('! clear_end_of_file'/1,
		   '_clearEndOfFile').
:- declare_foreign('! close_stream'/1,
		   '_closeStream').
:- declare_foreign('! error_stream'/1,
		   '_errorStream').
:- declare_foreign('! execute_sh_command'/2,
		   '_executeShCommand').
:- declare_foreign('! execute_shell_command'/2,
		   '_executeShellCommand').
:- declare_foreign('! file_name'/3,
		   '_fileName').
:- declare_foreign('! flush_stream'/1,
		   '_flushStream').
:- declare_foreign('! input_stream'/1,
		   '_inputStream').
:- declare_foreign('! is_present'/2,
		   '_isPresent').
:- declare_foreign('! is_readable'/2,
		   '_isReadable').
:- declare_foreign('! is_writable'/2,
		   '_isWritable').
:- declare_foreign('! null_device_name'/1,
		   '_nullDeviceName').
:- declare_foreign('! open_stream'/3,
		   '_openStream').
:- declare_foreign('! output_stream'/1,
		   '_outputStream').
:- declare_foreign('! prolog_arg_names'/1,
		   '_prologArgNames').
:- declare_foreign('! terminal'/2,
		   '_terminal').
:- declare_foreign('! var_number'/2,
		   '_varNumber').

#endif

