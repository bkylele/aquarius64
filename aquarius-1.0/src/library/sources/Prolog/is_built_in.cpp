/*
 * library/sources/Prolog/is_built_in.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"

:- mode('$ is_built_in'(A),deref(A),(atom(A);compound(A)),true,n).
'$ is_built_in'(!).
'$ is_built_in'('# call_compiled'(_,_)).
'$ is_built_in'('# clause 1 *2 *3'(_,_,_)).
'$ is_built_in'('# compare'(_,_,_,_)).
'$ is_built_in'('# compare_args'(_,_,_,_,_)).
'$ is_built_in'('# compare_names'(_,_,_)).
'$ is_built_in'('# ensure_functor_block'(_,_,_,_)).
'$ is_built_in'('# erase_item'(_,_,_,_,_,_)).
'$ is_built_in'('# get_atom'(_,_)).
'$ is_built_in'('# get_atom'(_,_,_,_,_)).
'$ is_built_in'('# hash_arg'(_,_)).
'$ is_built_in'('# hash_name'(_,_,_,_)).
'$ is_built_in'('# indexed_clause'(_,_,_,_,_)).
'$ is_built_in'('# indexed_clause'(_,_,_,_,_,_,_,_)).
'$ is_built_in'('# indexed_clause'(_,_,_,_,_,_,_,_,_,_)).
'$ is_built_in'('# merge'(_,_,_,_,_)).
'$ is_built_in'('# nonindexed_clause'(_,_,_,_)).
'$ is_built_in'('# nonindexed_clause'(_,_,_,_,_,_,_)).
'$ is_built_in'('# recorded'(_,_,_)).
'$ is_built_in'('# recorded'(_,_,_,_,_,_)).
'$ is_built_in'('# recorded 1 *2 *3'(_,_,_)).
'$ is_built_in'('# repeat').
'$ is_built_in'('# sweep_call_stack'(_,_,_)).
'$ is_built_in'('# type_number'(_,_)).
'$ is_built_in'('$ =.. *1'(_,_)).
'$ is_built_in'('$ =.. *1 2'(_,_,_,_)).
'$ is_built_in'('$ =.. *1 car(2)'(_,_,_)).
'$ is_built_in'('$ =.. 1'(_,_)).
'$ is_built_in'('$ =.. 1 2'(_,_,_)).
'$ is_built_in'('$ =.. 1 car(2)'(_,_,_)).
'$ is_built_in'('$ =.._args'(_,_,_)).
'$ is_built_in'('$ =.._args'(_,_,_,_)).
'$ is_built_in'('$ abolish'(_)).
'$ is_built_in'('$ abolish'(_,_)).
'$ is_built_in'('$ abolish'(_,_,_)).
'$ is_built_in'('$ abolish'(_,_,_,_)).
'$ is_built_in'('$ abolish 1'(_,_)).
'$ is_built_in'('$ abolish_1'(_,_)).
'$ is_built_in'('$ absolute_file_name'(_,_,_)).
'$ is_built_in'('$ absolute_file_name *2'(_,_,_)).
'$ is_built_in'('$ absolute_file_name 1 *2'(_,_,_)).
'$ is_built_in'('$ absolute_library_file_name 1 *2'(_,_,_)).
'$ is_built_in'('$ add'(_,_,_)).
'$ is_built_in'('$ add_error'(_,_)).
'$ is_built_in'('$ add_to_ref_id_hash_table'(_,_,_)).
'$ is_built_in'('$ and'(_,_,_)).
'$ is_built_in'('$ and_error'(_,_)).
'$ is_built_in'('$ arg *3'(_,_,_)).
'$ is_built_in'('$ arg 1'(_,_,_)).
'$ is_built_in'('$ arg 1 *3'(_,_,_)).
'$ is_built_in'('$ arg 1 2'(_,_,_)).
'$ is_built_in'('$ arg 1 2 *3'(_,_,_)).
'$ is_built_in'('$ arg 2'(_,_,_)).
'$ is_built_in'('$ arg 2 *3'(_,_,_)).
'$ is_built_in'('$ assert'(_,_,_)).
'$ is_built_in'('$ assert *2'(_,_,_,_)).
'$ is_built_in'('$ assert 1'(_,_,_,_,_)).
'$ is_built_in'('$ assert 1 *2'(_,_,_,_)).
'$ is_built_in'('$ assert_1'(_,_,_)).
'$ is_built_in'('$ asserta'(_)).
'$ is_built_in'('$ assertz'(_)).
'$ is_built_in'('$ at_end_of_file'(_)).
'$ is_built_in'('$ atom_chars *1'(_,_)).
'$ is_built_in'('$ atom_chars *1 2'(_,_)).
'$ is_built_in'('$ atom_chars *2'(_,_)).
'$ is_built_in'('$ atom_chars 1'(_,_)).
'$ is_built_in'('$ atom_chars 1 *2'(_,_)).
'$ is_built_in'('$ bagof'(_,_,_,_,_)).
'$ is_built_in'('$ bagof *3'(_,_,_)).
'$ is_built_in'('$ between'(_,_,_)).
'$ is_built_in'('$ break'(_)).
'$ is_built_in'('$ break'(_,_)).
'$ is_built_in'('$ c_strings_to_prolog_names'(_,_)).
'$ is_built_in'('$ call'(_,_)).
'$ is_built_in'('$ call_compiled'(_)).
'$ is_built_in'('$ call_disjunction'(_,_,_)).
'$ is_built_in'('$ call_dynamic'(_)).
'$ is_built_in'('$ call_foreign'(_)).
'$ is_built_in'('$ call_foreign'(_,_,_,_)).
'$ is_built_in'('$ cancel_op'(_,_)).
#if FLOAT
'$ is_built_in'('$ chars_to_fraction'(_,_,_,_,_)).
'$ is_built_in'('$ chars_to_fraction_1'(_,_,_,_,_)).
'$ is_built_in'('$ chars_to_integer'(_,_,_)).
'$ is_built_in'('$ chars_to_integer_1'(_,_,_)).
'$ is_built_in'('$ chars_to_number'(_,_,_,_)).
'$ is_built_in'('$ chars_to_number_1'(_,_,_,_)).
'$ is_built_in'('$ chars_to_number_2'(_,_,_,_)).
#else
'$ is_built_in'('$ chars_to_number'(_,_,_)).
'$ is_built_in'('$ chars_to_number_1'(_,_,_)).
'$ is_built_in'('$ chars_to_number_2'(_,_,_)).
#endif
'$ is_built_in'('$ check_expression'(_)).
'$ is_built_in'('$ classify_alpha_tail'(_)).
'$ is_built_in'('$ classify_first_and_last'(_,_,_)).
'$ is_built_in'('$ classify_last'(_,_)).
'$ is_built_in'('$ classify_name'(_,_)).
'$ is_built_in'('$ classify_symbol_tail'(_)).
'$ is_built_in'('$ clause *1'(_,_,_)).
'$ is_built_in'('$ clause *1 *2 3'(_,_,_)).
'$ is_built_in'('$ clause *3'(_,_,_)).
'$ is_built_in'('$ clause 1'(_,_,_)).
'$ is_built_in'('$ clause 3'(_,_,_)).
'$ is_built_in'('$ close'(_,_)).
'$ is_built_in'('$ close_file_name 1'(_)).
'$ is_built_in'('$ close_stream 1'(_)).
'$ is_built_in'('$ code_status_property'(_,_)).
'$ is_built_in'('$ compare *1'(_,_,_)).
'$ is_built_in'('$ compare 1'(_,_,_)).
'$ is_built_in'('$ complete_expression'(_,_,_,_,_,_)).
'$ is_built_in'('$ complete_expression'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ complete_expression_1'(_,_,_,_,_,_)).
'$ is_built_in'('$ control_option'(_,_,_)).
'$ is_built_in'('$ control_option'(_,_,_,_,_,_)).
'$ is_built_in'('$ control_option_with_arg_?'(_,_,_,_,_)).
'$ is_built_in'('$ copy_term *2'(_,_)).
'$ is_built_in'('$ current_atom'(_,_)).
'$ is_built_in'('$ current_atom *1'(_)).
'$ is_built_in'('$ current_input *1'(_)).
'$ is_built_in'('$ current_integer_key'(_,_)).
'$ is_built_in'('$ current_key *1'(_,_)).
'$ is_built_in'('$ current_key *1 *2'(_,_)).
'$ is_built_in'('$ current_key *1 2'(_,_)).
'$ is_built_in'('$ current_key 1'(_,_)).
'$ is_built_in'('$ current_key 1 *2'(_,_)).
'$ is_built_in'('$ current_key 1 *2'(_,_,_)).
'$ is_built_in'('$ current_op'(_,_,_)).
'$ is_built_in'('$ current_op *1 *2 3'(_,_,_)).
'$ is_built_in'('$ current_op *1 2 3'(_,_,_)).
'$ is_built_in'('$ current_op *2 *3'(_,_,_)).
'$ is_built_in'('$ current_op *2 3'(_,_,_)).
'$ is_built_in'('$ current_op *3'(_,_,_)).
'$ is_built_in'('$ current_op 2 *3'(_,_,_)).
'$ is_built_in'('$ current_op 2 3'(_,_,_)).
'$ is_built_in'('$ current_op 3'(_,_,_)).
'$ is_built_in'('$ current_output *1'(_)).
'$ is_built_in'('$ current_predicate *1'(_,_)).
'$ is_built_in'('$ current_predicate *1 *2'(_,_)).
'$ is_built_in'('$ current_predicate *1 2'(_,_)).
'$ is_built_in'('$ current_predicate 1'(_,_)).
'$ is_built_in'('$ current_predicate 1 *2'(_,_)).
'$ is_built_in'('$ current_predicate 1 *2'(_,_,_)).
'$ is_built_in'('$ current_stream'(_)).
'$ is_built_in'('$ current_stream'(_,_)).
'$ is_built_in'('$ current_stream *1 *2 *3'(_,_,_)).
'$ is_built_in'('$ current_stream *1 *2 3'(_,_,_)).
'$ is_built_in'('$ current_stream *2 *3'(_,_,_)).
'$ is_built_in'('$ current_stream *2 3'(_,_,_)).
'$ is_built_in'('$ current_stream *3'(_,_,_)).
'$ is_built_in'('$ current_stream 3'(_,_,_)).
'$ is_built_in'('$ declare_dynamic'(_)).
'$ is_built_in'('$ declare_dynamic'(_,_,_,_)).
'$ is_built_in'('$ declare_dynamic'(_,_,_,_,_,_)).
'$ is_built_in'('$ declare_dynamic_1'(_)).
'$ is_built_in'('$ declare_dynamic_1'(_,_,_,_)).
'$ is_built_in'('$ define_op'(_,_,_)).
'$ is_built_in'('$ delete_call'(_,_,_,_)).
'$ is_built_in'('$ delete_item'(_,_,_)).
'$ is_built_in'('$ delete_from_ref_id_hash_table'(_)).
'$ is_built_in'('$ delete_stream'(_)).
'$ is_built_in'('$ detokenise'(_,_)).
'$ is_built_in'('$ digit_to_integer'(_,_)).
'$ is_built_in'('$ display_break_prompt'(_)).
'$ is_built_in'('$ display_solution'(_,_)).
'$ is_built_in'('$ div'(_,_,_)).
'$ is_built_in'('$ div_error'(_,_)).
'$ is_built_in'('$ ensure_functor_block'(_,_)).
'$ is_built_in'('$ enumerate_bags'(_,_,_)).
'$ is_built_in'('$ enumerate_bags'(_,_,_,_)).
'$ is_built_in'('$ enumerate_bags'(_,_,_,_,_)).
'$ is_built_in'('$ enumerate_flags'(_)).
'$ is_built_in'('$ eq'(_,_)).
'$ is_built_in'('$ eq_error'(_,_)).
'$ is_built_in'('$ erase'(_,_)).
'$ is_built_in'('$ erase 1'(_)).
'$ is_built_in'('$ erase_item'(_,_)).
'$ is_built_in'('$ error_data'(_,_,_,_)).
'$ is_built_in'('$ escape_substitution'(_,_)).
'$ is_built_in'('$ expand_arithmetic'(_,_)).
'$ is_built_in'('$ expand_arithmetic_1'(_,_)).
'$ is_built_in'('$ expand_body'(_,_,_,_,_,_)).
'$ is_built_in'('$ expand_expression'(_,_,_,_)).
'$ is_built_in'('$ expand_goal'(_,_)).
'$ is_built_in'('$ expand_goal'(_,_,_,_,_,_)).
'$ is_built_in'('$ expand_head'(_,_,_,_,_)).
'$ is_built_in'('$ expand_head'(_,_,_,_,_,_)).
'$ is_built_in'('$ expand_terminals'(_,_,_,_,_)).
'$ is_built_in'('$ expect_token'(_,_,_)).
#if FLOAT
'$ is_built_in'('$ exponent_to_chars'(_,_,_)).
#endif
'$ is_built_in'('$ fadd_error'(_,_)).
'$ is_built_in'('$ fdiv_error'(_,_)).
'$ is_built_in'('$ feq_error'(_,_)).
'$ is_built_in'('$ fge_error'(_,_)).
'$ is_built_in'('$ fgt_error'(_,_)).
'$ is_built_in'('$ find_in_ref_id_hash_table'(_,_)).
'$ is_built_in'('$ find_in_ref_id_hash_table'(_,_,_)).
'$ is_built_in'('$ find_stream_block'(_,_)).
'$ is_built_in'('$ find_stream_block'(_,_,_)).
'$ is_built_in'('$ findall *3'(_,_,_)).
'$ is_built_in'('$ fle_error'(_,_)).
#if FLOAT
'$ is_built_in'('$ float_to_chars'(_,_,_,_)).
'$ is_built_in'('$ float_to_chars_1'(_,_,_,_)).
'$ is_built_in'('$ float_to_mantissa_and_exponent'(_,_,_,_)).
'$ is_built_in'('$ float_to_mantissa_and_exponent_1'(_,_,_,_)).
#endif
'$ is_built_in'('$ flt'(_,_)).
'$ is_built_in'('$ flt_error'(_)).
'$ is_built_in'('$ flt_error'(_,_)).
'$ is_built_in'('$ flush_output 1'(_)).
'$ is_built_in'('$ fmul_error'(_,_)).
'$ is_built_in'('$ fne_error'(_,_)).
'$ is_built_in'('$ foreign_to_prolog'(_,_,_,_,_,_)).
'$ is_built_in'('$ foreign_to_prolog_1'(_,_,_,_,_)).
'$ is_built_in'('$ format'(_,_,_)).
'$ is_built_in'('$ format 1'(_,_,_)).
'$ is_built_in'('$ format_1'(_,_,_)).
#if FLOAT
'$ is_built_in'('$ fraction_to_chars'(_,_,_,_,_)).
#endif
'$ is_built_in'('$ free_var'(_,_,_,_,_,_)).
'$ is_built_in'('$ free_vars'(_,_,_,_,_,_)).
'$ is_built_in'('$ free_vars'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ fsub_error'(_,_)).
'$ is_built_in'('$ functor *1'(_,_,_)).
'$ is_built_in'('$ functor *1 2'(_,_,_)).
'$ is_built_in'('$ functor *1 2 3'(_,_,_)).
'$ is_built_in'('$ functor *1 3'(_,_,_)).
'$ is_built_in'('$ functor *2'(_,_,_)).
'$ is_built_in'('$ functor *2 *3'(_,_,_)).
'$ is_built_in'('$ functor *3'(_,_,_)).
'$ is_built_in'('$ functor 1'(_,_,_)).
'$ is_built_in'('$ functor 1 *2'(_,_,_)).
'$ is_built_in'('$ functor 1 *2 *3'(_,_,_)).
'$ is_built_in'('$ functor 1 *2 3'(_,_,_)).
'$ is_built_in'('$ functor 1 *3'(_,_,_)).
'$ is_built_in'('$ functor 1 2'(_,_,_)).
'$ is_built_in'('$ functor 1 2 *3'(_,_,_)).
'$ is_built_in'('$ functor 1 2 3'(_,_,_)).
'$ is_built_in'('$ functor 1 3'(_,_,_)).
'$ is_built_in'('$ functor 2'(_,_,_)).
'$ is_built_in'('$ functor 2 3'(_,_,_)).
'$ is_built_in'('$ functor 3'(_,_,_)).
'$ is_built_in'('$ ge'(_,_)).
'$ is_built_in'('$ ge_error'(_,_)).
#if FLOAT
'$ is_built_in'('$ ge_radix_to_mantissa_and_exponent'(_,_,_,_,_)).
#endif
'$ is_built_in'('$ get'(_,_)).
'$ is_built_in'('$ get'(_,_,_)).
'$ is_built_in'('$ get *1'(_,_,_)).
'$ is_built_in'('$ get0'(_,_,_)).
'$ is_built_in'('$ get0 *1'(_,_,_)).
'$ is_built_in'('$ get_state_block'(_,_)).
'$ is_built_in'('$ get_state_block'(_,_,_,_)).
'$ is_built_in'('$ ground'(_,_)).
'$ is_built_in'('$ gt'(_,_)).
'$ is_built_in'('$ gt_error'(_,_)).
'$ is_built_in'('$ halve'(_,_,_,_)).
'$ is_built_in'('$ handle_error'(_,_,_)).
'$ is_built_in'('$ handle_syntax_error'(_)).
'$ is_built_in'('$ handle_syntax_error'(_,_)).
'$ is_built_in'('$ handle_syntax_error'(_,_,_)).
'$ is_built_in'('$ hash_name'(_,_,_,_)).
'$ is_built_in'('$ id_stream'(_,_)).
'$ is_built_in'('$ infix_op'(_,_,_,_)).
'$ is_built_in'('$ instance'(_,_,_)).
'$ is_built_in'('$ instance 1'(_,_)).
'$ is_built_in'('$ int'(_,_)).
'$ is_built_in'('$ int_error'(_)).
'$ is_built_in'('$ integer_is'(_,_)).
'$ is_built_in'('$ integer_key_record'(_,_,_,_,_,_)).
'$ is_built_in'('$ integer_key_recorded'(_,_,_,_)).
'$ is_built_in'('$ integer_key_tree_traverse'(_,_)).
'$ is_built_in'('$ integer_to_chars'(_,_,_,_)).
'$ is_built_in'('$ integer_to_chars_1'(_,_,_,_)).
'$ is_built_in'('$ integer_to_digit'(_,_,_)).
#if FLOAT
'$ is_built_in'('$ integer_to_digit_with_rounding'(_,_,_,_)).
#endif
'$ is_built_in'('$ is'(_,_)).
'$ is_built_in'('$ is *1'(_,_)).
'$ is_built_in'('$ is_1'(_,_)).
'$ is_built_in'('$ is_built_in'(_)).
'$ is_built_in'('$ is_chars'(_)).
'$ is_built_in'('$ is_current_input_stream'(_)).
'$ is_built_in'('$ is_current_output_stream'(_)).
'$ is_built_in'('$ is_current_stream'(_)).
'$ is_built_in'('$ is_escape_candidate'(_,_)).
'$ is_built_in'('$ is_key-value_list'(_)).
'$ is_built_in'('$ is_legal_dynamic_clause'(_,_,_,_)).
'$ is_built_in'('$ is_legal_dynamic_head'(_,_)).
'$ is_built_in'('$ is_legal_flag'(_)).
'$ is_built_in'('$ is_legal_flag_value'(_,_)).
'$ is_built_in'('$ is_legal_key'(_)).
'$ is_built_in'('$ is_legal_mode'(_)).
'$ is_built_in'('$ is_legal_op_type'(_)).
'$ is_built_in'('$ is_legal_predicate_property'(_)).
'$ is_built_in'('$ is_legal_statistics_specifier'(_)).
'$ is_built_in'('$ is_partial_chars'(_)).
'$ is_built_in'('$ is_partial_key-value_list'(_)).
'$ is_built_in'('$ is_proper_chars'(_)).
'$ is_built_in'('$ is_proper_key-value_list'(_)).
'$ is_built_in'('$ is_standard_stream'(_)).
'$ is_built_in'('$ is_terminal'(_,_)).
'$ is_built_in'('$ keysort *2'(_,_)).
'$ is_built_in'('$ keysort 1'(_,_)).
'$ is_built_in'('$ keysort 1 *2'(_,_)).
'$ is_built_in'('$ le'(_,_)).
'$ is_built_in'('$ le_error'(_,_)).
'$ is_built_in'('$ leading_zeroes_and_decimal_point'(_,_,_)).
'$ is_built_in'('$ length *2'(_,_)).
'$ is_built_in'('$ length 1'(_,_)).
'$ is_built_in'('$ length 1 *2'(_,_,_)).
'$ is_built_in'('$ length 1 2'(_,_)).
'$ is_built_in'('$ length 2'(_,_)).
'$ is_built_in'('$ list_instances'(_,_)).
'$ is_built_in'('$ list_instances'(_,_,_)).
'$ is_built_in'('$ list_instances'(_,_,_,_)).
'$ is_built_in'('$ list_instances'(_,_,_,_,_)).
'$ is_built_in'('$ listing'(_)).
'$ is_built_in'('$ listing_1'(_)).
'$ is_built_in'('$ listing_2'(_)).
'$ is_built_in'('$ load'(_,_,_,_)).
'$ is_built_in'('$ load_1'(_,_,_,_)).
'$ is_built_in'('$ load_file'(_,_,_)).
'$ is_built_in'('$ load_file_1'(_,_,_)).
'$ is_built_in'('$ load_files'(_,_,_)).
'$ is_built_in'('$ lt'(_,_)).
#if FLOAT
'$ is_built_in'('$ lt_1_to_mantissa_and_exponent'(_,_,_,_,_)).
#endif
'$ is_built_in'('$ lt_error'(_,_)).
'$ is_built_in'('$ make_master_key'(_,_,_)).
'$ is_built_in'('$ make_master_key_1'(_,_,_,_,_)).
'$ is_built_in'('$ maybe_close_parenthesis'(_,_,_,_)).
'$ is_built_in'('$ maybe_open_parenthesis'(_,_,_,_)).
'$ is_built_in'('$ maybe_prompt'(_,_)).
'$ is_built_in'('$ maybe_space'(_,_)).
'$ is_built_in'('$ mod_error'(_,_)).
'$ is_built_in'('$ msort *2'(_,_)).
'$ is_built_in'('$ msort 1'(_,_)).
'$ is_built_in'('$ msort 1 *2'(_,_)).
'$ is_built_in'('$ mul'(_,_,_)).
'$ is_built_in'('$ mul_error'(_,_)).
'$ is_built_in'('$ name *1'(_,_)).
'$ is_built_in'('$ name *1 2'(_,_)).
'$ is_built_in'('$ name *2'(_,_)).
'$ is_built_in'('$ name 1'(_,_)).
'$ is_built_in'('$ name 1 *2'(_,_)).
'$ is_built_in'('$ names_to_args'(_,_)).
'$ is_built_in'('$ ne'(_,_)).
'$ is_built_in'('$ ne_error'(_,_)).
'$ is_built_in'('$ neg'(_,_)).
'$ is_built_in'('$ not'(_,_)).
'$ is_built_in'('$ not_error'(_)).
'$ is_built_in'('$ number_chars *1'(_,_)).
'$ is_built_in'('$ number_chars *1 2'(_,_)).
'$ is_built_in'('$ number_chars *2'(_,_)).
'$ is_built_in'('$ number_chars 1'(_,_)).
'$ is_built_in'('$ number_chars 1 *2'(_,_)).
'$ is_built_in'('$ numbervars *3'(_,_,_)).
'$ is_built_in'('$ numbervars 2'(_,_,_)).
'$ is_built_in'('$ numbervars 2 *3'(_,_,_)).
'$ is_built_in'('$ numbervars_args'(_,_,_,_,_)).
'$ is_built_in'('$ op'(_,_,_,_)).
'$ is_built_in'('$ op 1'(_,_,_,_)).
'$ is_built_in'('$ op 1 2'(_,_,_,_)).
'$ is_built_in'('$ op 1 2 3'(_,_,_)).
'$ is_built_in'('$ op_1'(_,_,_,_)).
'$ is_built_in'('$ open'(_,_,_,_)).
'$ is_built_in'('$ open 1'(_,_,_,_)).
'$ is_built_in'('$ open 1 2'(_,_,_,_)).
'$ is_built_in'('$ open 1 2 *3'(_,_,_,_)).
'$ is_built_in'('$ open_standard_stream'(_)).
'$ is_built_in'('$ or'(_,_,_)).
'$ is_built_in'('$ or_error'(_,_)).
'$ is_built_in'('$ parse_args'(_,_,_)).
'$ is_built_in'('$ parse_expression'(_,_,_,_)).
'$ is_built_in'('$ parse_expression'(_,_,_,_,_)).
'$ is_built_in'('$ parse_prefix_op_expression'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ parse_tail'(_,_,_)).
'$ is_built_in'('$ phrase'(_,_,_,_)).
'$ is_built_in'('$ portray_body'(_,_,_,_)).
'$ is_built_in'('$ portray_clause'(_,_)).
'$ is_built_in'('$ postfix_op'(_,_,_)).
'$ is_built_in'('$ predicate_property *1'(_,_)).
'$ is_built_in'('$ predicate_property *1 *2'(_,_)).
'$ is_built_in'('$ predicate_property *1 *2'(_,_,_,_)).
'$ is_built_in'('$ predicate_property 1'(_,_)).
'$ is_built_in'('$ predicate_property 1 *2'(_,_)).
'$ is_built_in'('$ prefix_op'(_,_,_)).
'$ is_built_in'('$ prefix_op_may_parse_as_atom'(_,_,_)).
'$ is_built_in'('$ prefix_op_may_parse_as_atom'(_,_,_,_)).
'$ is_built_in'('$ process_quantifier'(_,_,_,_)).
'$ is_built_in'('$ prolog_clause'(_,_,_)).
'$ is_built_in'('$ prolog_flag 1'(_,_)).
'$ is_built_in'('$ prolog_flag 1'(_,_,_)).
'$ is_built_in'('$ prolog_flag 1 3'(_,_,_)).
'$ is_built_in'('$ prolog_to_foreign'(_,_,_,_,_,_)).
'$ is_built_in'('$ prolog_to_foreign'(_,_,_,_,_,_,_)).
'$ is_built_in'('$ prompt'(_)).
'$ is_built_in'('$ prompt 2'(_,_)).
'$ is_built_in'('$ punctuation_char'(_)).
'$ is_built_in'('$ put'(_,_)).
'$ is_built_in'('$ put_1'(_,_)).
'$ is_built_in'('$ quo'(_,_,_)).
'$ is_built_in'('$ read'(_,_,_,_)).
'$ is_built_in'('$ read_1'(_,_,_)).
'$ is_built_in'('$ read_after_.'(_,_,_,_,_)).
'$ is_built_in'('$ read_after_/'(_,_,_,_,_)).
'$ is_built_in'('$ read_after_['(_,_,_,_,_)).
'$ is_built_in'('$ read_after_atom'(_,_,_,_,_)).
'$ is_built_in'('$ read_after_{'(_,_,_,_,_)).
'$ is_built_in'('$ read_alphanumeric'(_,_,_)).
'$ is_built_in'('$ read_escaped'(_,_,_)).
'$ is_built_in'('$ read_escaped'(_,_,_,_)).
'$ is_built_in'('$ read_fraction'(_,_,_,_,_)).
'$ is_built_in'('$ read_integer'(_,_,_,_)).
'$ is_built_in'('$ read_integer'(_,_,_,_,_,_)).
'$ is_built_in'('$ read_integer'(_,_,_,_,_,_,_)).
#if FLOAT
'$ is_built_in'('$ read_number'(_,_,_,_,_,_)).
#else
'$ is_built_in'('$ read_number'(_,_,_,_,_)).
#endif
'$ is_built_in'('$ read_octal_2'(_,_,_,_)).
'$ is_built_in'('$ read_octal_3'(_,_,_,_)).
'$ is_built_in'('$ read_quoted'(_,_,_,_,_)).
'$ is_built_in'('$ read_quoted_1'(_,_,_,_,_)).
'$ is_built_in'('$ read_symbol'(_,_,_)).
'$ is_built_in'('$ read_tokens'(_,_,_,_)).
'$ is_built_in'('$ read_tokens'(_,_,_,_,_,_)).
'$ is_built_in'('$ record'(_,_,_)).
'$ is_built_in'('$ record 1 *3'(_,_,_,_)).
'$ is_built_in'('$ recorda *3'(_,_,_)).
'$ is_built_in'('$ recorda 1'(_,_,_)).
'$ is_built_in'('$ recorded *1'(_,_,_)).
'$ is_built_in'('$ recorded *1 *2 3'(_,_,_)).
'$ is_built_in'('$ recorded *3'(_,_,_)).
'$ is_built_in'('$ recorded 1'(_,_,_)).
'$ is_built_in'('$ recorded 3'(_,_,_)).
'$ is_built_in'('$ recordz *3'(_,_,_)).
'$ is_built_in'('$ recordz 1'(_,_,_)).
'$ is_built_in'('$ rem'(_,_,_)).
'$ is_built_in'('$ reset').
'$ is_built_in'('$ restore_free_variables'(_,_,_,_)).
'$ is_built_in'('$ retractall 1'(_)).
#if FLOAT
'$ is_built_in'('$ rounding_direction'(_,_,_)).
#endif
'$ is_built_in'('$ save_instances'(_,_)).
#if FLOAT
'$ is_built_in'('$ scale_float'(_,_,_)).
#endif
'$ is_built_in'('$ section_number'(_,_)).
'$ is_built_in'('$ see_file_name 1'(_)).
'$ is_built_in'('$ see_library_file_name 1'(_)).
'$ is_built_in'('$ see_user').
'$ is_built_in'('$ seeing *1'(_)).
'$ is_built_in'('$ sense'(_,_,_)).
'$ is_built_in'('$ set_input'(_,_)).
'$ is_built_in'('$ set_input 1'(_)).
'$ is_built_in'('$ set_output'(_,_)).
'$ is_built_in'('$ set_output 1'(_)).
'$ is_built_in'('$ setarg 1'(_,_,_)).
'$ is_built_in'('$ setarg 1 2'(_,_,_)).
'$ is_built_in'('$ setarg 2'(_,_,_)).
'$ is_built_in'('$ setof *3'(_,_,_)).
#if FLOAT
'$ is_built_in'('$ significant_digits'(_,_,_)).
#endif
'$ is_built_in'('$ skip'(_,_,_)).
'$ is_built_in'('$ skip 1'(_,_,_)).
'$ is_built_in'('$ skip_1'(_,_,_)).
'$ is_built_in'('$ skip_2'(_,_,_)).
'$ is_built_in'('$ skip_comment'(_,_,_,_,_)).
'$ is_built_in'('$ skip_comment_1'(_,_,_,_,_)).
'$ is_built_in'('$ sll'(_,_,_)).
'$ is_built_in'('$ sll_error'(_,_)).
'$ is_built_in'('$ sort'(_,_,_,_)).
'$ is_built_in'('$ sort *2'(_,_)).
'$ is_built_in'('$ sort 1'(_,_)).
'$ is_built_in'('$ sort 1 *2'(_,_)).
'$ is_built_in'('$ source_file'(_)).
'$ is_built_in'('$ source_file'(_,_)).
'$ is_built_in'('$ source_file 1'(_,_)).
'$ is_built_in'('$ sra'(_,_,_)).
'$ is_built_in'('$ sra_error'(_,_)).
'$ is_built_in'('$ statistics_gc'(_,_)).
'$ is_built_in'('$ statistics_integer'(_)).
'$ is_built_in'('$ statistics_memory'(_,_,_)).
'$ is_built_in'('$ statistics_time'(_)).
'$ is_built_in'('$ steparg 1'(_,_,_)).
'$ is_built_in'('$ steparg 1 2'(_,_,_)).
'$ is_built_in'('$ steparg 2'(_,_,_)).
'$ is_built_in'('$ stream_id'(_,_)).
'$ is_built_in'('$ stream_property'(_,_,_,_)).
'$ is_built_in'('$ stream_property 1'(_,_,_,_)).
'$ is_built_in'('$ stream_property 1 *2'(_,_,_)).
#if FLOAT
'$ is_built_in'('$ strip_trailing_zeroes'(_,_)).
'$ is_built_in'('$ strip_trailing_zeroes'(_,_,_)).
#endif
'$ is_built_in'('$ sub'(_,_,_)).
'$ is_built_in'('$ sub_error'(_,_)).
'$ is_built_in'('$ symbol_char'(_)).
'$ is_built_in'('$ syntax_error_data'(_,_)).
'$ is_built_in'('$ tab'(_)).
'$ is_built_in'('$ tab'(_,_)).
'$ is_built_in'('$ tab_1'(_,_)).
'$ is_built_in'('$ table_to_list'(_,_)).
'$ is_built_in'('$ table_to_list'(_,_,_)).
'$ is_built_in'('$ table_to_list_1'(_,_,_)).
'$ is_built_in'('$ table_to_list_1'(_,_,_,_)).
'$ is_built_in'('$ table_to_list_2'(_,_,_)).
'$ is_built_in'('$ tell_file_name 1'(_)).
'$ is_built_in'('$ tell_library_file_name 1'(_)).
'$ is_built_in'('$ tell_user').
'$ is_built_in'('$ telling *1'(_)).
'$ is_built_in'('$ terminate_list'(_)).
'$ is_built_in'('$ top_level').
'$ is_built_in'('$ unify_args'(_,_,_)).
'$ is_built_in'('$ var_in_free_vars'(_,_)).
'$ is_built_in'('$ var_in_term'(_,_)).
'$ is_built_in'('$ var_in_term'(_,_,_)).
'$ is_built_in'('$ var_table'(_,_,_)).
'$ is_built_in'('$ var_table'(_,_,_,_)).
'$ is_built_in'('$ write'(_,_,_,_,_)).
'$ is_built_in'('$ write'(_,_,_,_,_,_)).
'$ is_built_in'('$ write'(_,_,_,_,_,_,_,_)).
'$ is_built_in'('$ write_args'(_,_,_,_,_,_)).
'$ is_built_in'('$ write_atom'(_,_,_,_,_)).
'$ is_built_in'('$ write_infix_op'(_,_,_,_,_)).
'$ is_built_in'('$ write_name'(_)).
'$ is_built_in'('$ write_name'(_,_)).
'$ is_built_in'('$ write_postfix_op'(_,_,_,_,_)).
'$ is_built_in'('$ write_prefix'(_,_)).
'$ is_built_in'('$ write_prefix_op'(_,_,_,_,_)).
'$ is_built_in'('$ write_tail'(_,_,_)).
'$ is_built_in'('$ write_token'(_,_,_)).
'$ is_built_in'('$ write_token_sequence'(_,_)).
'$ is_built_in'('$ write_token_sequence'(_,_,_)).
'$ is_built_in'('$ write_var'(_)).
'$ is_built_in'(','(_,_)).
'$ is_built_in'(->(_,_)).
'$ is_built_in'(:-(_,_)).
'$ is_built_in'(;(_,_)).
'$ is_built_in'(<(_,_)).
'$ is_built_in'(=..(_,_)).
'$ is_built_in'(=:=(_,_)).
'$ is_built_in'(=<(_,_)).
'$ is_built_in'(==(_,_)).
'$ is_built_in'(=\=(_,_)).
'$ is_built_in'(>(_,_)).
'$ is_built_in'(>=(_,_)).
'$ is_built_in'(@<(_,_)).
'$ is_built_in'(@=<(_,_)).
'$ is_built_in'(@>(_,_)).
'$ is_built_in'(@>=(_,_)).
'$ is_built_in'(\+(_)).
'$ is_built_in'(\==(_,_)).
'$ is_built_in'(abolish(_)).
'$ is_built_in'(abolish(_,_)).
'$ is_built_in'(abort).
'$ is_built_in'(absolute_file_name(_,_)).
'$ is_built_in'(arg(_,_,_)).
'$ is_built_in'(assert(_)).
'$ is_built_in'(assert(_,_)).
'$ is_built_in'(asserta(_)).
'$ is_built_in'(asserta(_,_)).
'$ is_built_in'(assertz(_)).
'$ is_built_in'(assertz(_,_)).
'$ is_built_in'(atom_chars(_,_)).
'$ is_built_in'(bagof(_,_,_)).
'$ is_built_in'(break).
'$ is_built_in'(call(_)).
'$ is_built_in'(character_count(_,_)).
'$ is_built_in'(clause(_,_)).
'$ is_built_in'(clause(_,_,_)).
'$ is_built_in'(close(_)).
'$ is_built_in'(compare(_,_,_)).
'$ is_built_in'(consult(_)).
'$ is_built_in'(copy_term(_,_)).
'$ is_built_in'(current_atom(_)).
'$ is_built_in'(current_input(_)).
'$ is_built_in'(current_key(_,_)).
'$ is_built_in'(current_op(_,_,_)).
'$ is_built_in'(current_output(_)).
'$ is_built_in'(current_predicate(_,_)).
'$ is_built_in'(current_stream(_,_,_)).
'$ is_built_in'(display(_)).
'$ is_built_in'(ensure_loaded(_)).
'$ is_built_in'(erase(_)).
'$ is_built_in'(error_data(_,_,_,_)).
'$ is_built_in'(expand_term(_,_)).
'$ is_built_in'(fail).
'$ is_built_in'(false).
'$ is_built_in'(file_error_condition(_)).
'$ is_built_in'(fileerrors).
'$ is_built_in'(findall(_,_,_)).
'$ is_built_in'(flush_output(_)).
'$ is_built_in'(foreign(_,_,_)).
'$ is_built_in'(format(_,_)).
'$ is_built_in'(format(_,_,_)).
'$ is_built_in'(functor(_,_,_)).
'$ is_built_in'(garbage_collect).
'$ is_built_in'(get(_)).
'$ is_built_in'(get(_,_)).
'$ is_built_in'(get0(_)).
'$ is_built_in'(get0(_,_)).
'$ is_built_in'(ground(_)).
'$ is_built_in'(halt).
'$ is_built_in'(instance(_,_)).
'$ is_built_in'(is(_,_)).
'$ is_built_in'(is_list(_)).
'$ is_built_in'(is_partial_list(_)).
'$ is_built_in'(is_proper_list(_)).
'$ is_built_in'(keysort(_,_)).
'$ is_built_in'(length(_,_)).
'$ is_built_in'(line_count(_,_)).
'$ is_built_in'(line_position(_,_)).
'$ is_built_in'(listing).
'$ is_built_in'(listing(_)).
'$ is_built_in'(msort(_,_)).
'$ is_built_in'(name(_,_)).
'$ is_built_in'(nl).
'$ is_built_in'(nl(_)).
'$ is_built_in'(nofileerrors).
'$ is_built_in'(number_chars(_,_)).
'$ is_built_in'(numbervars(_,_,_)).
'$ is_built_in'(op(_,_,_)).
'$ is_built_in'(open(_,_,_)).
'$ is_built_in'(open_null_stream(_)).
'$ is_built_in'(otherwise).
'$ is_built_in'(phrase(_,_)).
'$ is_built_in'(phrase(_,_,_)).
'$ is_built_in'(portray_clause(_)).
'$ is_built_in'(predicate_property(_,_)).
'$ is_built_in'(print(_)).
'$ is_built_in'(print(_,_)).
'$ is_built_in'(prolog_flag(_,_)).
'$ is_built_in'(prolog_flag(_,_,_)).
'$ is_built_in'(prompt(_,_)).
'$ is_built_in'(put(_)).
'$ is_built_in'(put(_,_)).
'$ is_built_in'(read(_)).
'$ is_built_in'(read(_,_)).
'$ is_built_in'(reconsult(_)).
'$ is_built_in'(recorda(_,_,_)).
'$ is_built_in'(recorded(_,_,_)).
'$ is_built_in'(recordz(_,_,_)).
'$ is_built_in'(repeat).
'$ is_built_in'(retract(_)).
'$ is_built_in'(retractall(_)).
'$ is_built_in'(see(_)).
'$ is_built_in'(seeing(_)).
'$ is_built_in'(seen).
'$ is_built_in'(set_input(_)).
'$ is_built_in'(set_output(_)).
'$ is_built_in'(setarg(_,_,_)).
'$ is_built_in'(setof(_,_,_)).
'$ is_built_in'(skip(_)).
'$ is_built_in'(skip(_,_)).
'$ is_built_in'(sort(_,_)).
'$ is_built_in'(source_file(_)).
'$ is_built_in'(source_file(_,_)).
'$ is_built_in'(statistics).
'$ is_built_in'(statistics(_,_)).
'$ is_built_in'(step).
'$ is_built_in'(steparg(_,_,_)).
'$ is_built_in'(tab(_)).
'$ is_built_in'(tab(_,_)).
'$ is_built_in'(tell(_)).
'$ is_built_in'(telling(_)).
'$ is_built_in'(told).
'$ is_built_in'(true).
'$ is_built_in'(ttyflush).
'$ is_built_in'(ttyget(_)).
'$ is_built_in'(ttyget0(_)).
'$ is_built_in'(ttynl).
'$ is_built_in'(ttyput(_)).
'$ is_built_in'(ttyskip(_)).
'$ is_built_in'(ttytab(_)).
'$ is_built_in'(type_failure_condition(_)).
'$ is_built_in'(unix(_)).
'$ is_built_in'(unknown(_,_)).
'$ is_built_in'(unknown_predicate_condition(_)).
'$ is_built_in'(write(_)).
'$ is_built_in'(write(_,_)).
'$ is_built_in'(write_canonical(_)).
'$ is_built_in'(write_canonical(_,_)).
'$ is_built_in'(writeq(_)).
'$ is_built_in'(writeq(_,_)).
'$ is_built_in'([_|_]).
