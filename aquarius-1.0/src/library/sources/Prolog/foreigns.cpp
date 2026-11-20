/*
 * library/sources/Prolog/foreigns.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"

foreign(absoluteFileName,
	c,
	'! absolute_file_name'(+string, [-string])).
foreign(atEndOfFile,
	c,
	'! at_end_of_file'(+address('FILE'), [-string])).
foreign(changeDirectory,
	c,
	'! change_directory'(+string, [-string])).
foreign(clearEndOfFile,
	c,
	'! clear_end_of_file'(+address('FILE'))).
foreign(closeStream,
	c,
	'! close_stream'(+address('FILE'))).
foreign(errorStream,
	c,
	'! error_stream'([-address('FILE')])).
foreign(executeShCommand,
	c,
	'! execute_sh_command'(+string, [-string])).
foreign(executeShellCommand,
	c,
	'! execute_shell_command'(+string, [-string])).
foreign(fileName,
	c,
	'! file_name'(+string, +string, [-string])).
foreign(flushStream,
	c,
	'! flush_stream'(+address('FILE'))).
foreign(inputStream,
	c,
	'! input_stream'([-address('FILE')])).
foreign(isPresent,
	c,
	'! is_present'(+string, [-string])).
foreign(isReadable,
	c,
	'! is_readable'(+string, [-string])).
foreign(isWritable,
	c,
	'! is_writable'(+string, [-string])).
foreign(nullDeviceName,
	c,
	'! null_device_name'([-string])).
foreign(openStream,
	c,
	'! open_stream'(+string, +string, [-address('FILE')])).
foreign(outputStream,
	c,
	'! output_stream'([-address('FILE')])).
foreign(prologArgNames,
	c,
	'! prolog_arg_names'([-strings_descriptor_address])).
foreign(statistics,
	c,
	'! statistics'(+integer, +integer, -integer, -integer, -integer)).
foreign(terminal,
	c,
	'! terminal'(+address('FILE'), [-integer])).
foreign(varNumber,
	c,
	'! var_number'(+word, [-integer])).
