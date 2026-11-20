/* Native runtime routines reached from hand-written runtime BAM through
 * call_c/1 (translator) and aq_runtime_service action AQ_SERVICE_NATIVE.
 * They replace the MIPS intermediate-code parts of
 * library/sources/Assembly/{choice_points,control,foreign,garbage_collect,
 * input_output}.cpp. Also read by translator/config.pl.
 */
#ifndef AQ_NATIVES_H
#define AQ_NATIVES_H

#define AQ_SERVICE_NATIVE 6

/* Return codes of a native routine. */
#define AQ_NATIVE_CONTINUE 0
#define AQ_NATIVE_FAIL 1
#define AQ_NATIVE_EXIT 2

#define AQ_NATIVE_GET_RETRY_ADDRESS 2
#define AQ_NATIVE_HALT 3
#define AQ_NATIVE_GLOBAL_FAILURE 4
#define AQ_NATIVE_GARBAGE_COLLECT 5
#define AQ_NATIVE_GET0 6
#define AQ_NATIVE_UNGET 7
#define AQ_NATIVE_PUT 8
#define AQ_NATIVE_PROLOG_ADDRESS_TO_C_ADDRESS 9
#define AQ_NATIVE_PROLOG_INTEGER_TO_C_INTEGER 10
#define AQ_NATIVE_PROLOG_NAME_TO_C_STRING 11
#define AQ_NATIVE_RESERVE_C_INTEGER 13
#define AQ_NATIVE_CALL_C 14
#define AQ_NATIVE_C_ADDRESS_TO_PROLOG_ADDRESS 15
#define AQ_NATIVE_C_INTEGER_TO_PROLOG_INTEGER 16
#define AQ_NATIVE_C_INTEGER_OUTPUT_TO_PROLOG_INTEGER 17
#define AQ_NATIVE_C_VECTOR_DESCRIPTOR_ADDRESS_TO_PROLOG_LIST 18
#define AQ_NATIVE_C_STRING_TO_PROLOG_NAME 19
#define AQ_NATIVE_ABORT_RESTORE 20
#define AQ_NATIVE_ABORT_RESUME 21
#define AQ_NATIVE_COUNT 22
#endif
