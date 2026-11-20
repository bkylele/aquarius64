:- intermediate_input.
simple_procedure('@ garbage_collect'/0).
	sw(hb,&(hb)).
	sw(h,&(h)).
	sw(sda_queue_next,&(sda_queue_next)).
	sw(tr,&(tr)).
	sw(e,&(e)).
	sw(b,&(b)).
	call_c(garbageCollect,[]).
	lw(hb,&(hb)).
	lw(h,&(h)).
	lw(tr,&(tr)).
	j(tcp).
