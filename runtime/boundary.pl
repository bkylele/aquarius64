% Replaces manager Assembly/start_up and global success/failure entry pieces.
% LLVM C/tailcc boundary: only entry calls normally; BAM transfers stay musttail.
:- module(aq_boundary, [write_boundary/1, runtime_entries/1]).
:- use_module('../translator/config').
:- use_module('../translator/control', [entry_symbol/2]).
runtime_entries(['$aq_collect_heap'/0,'$aq_collect_firm'/0,'$aq_collect_trail'/0]).
write_boundary(Path) :-
    setup_call_cleanup(open(Path,write,S),with_output_to(S,emit),close(S)).
emit :-
    word_type(W), word_bytes(Bytes), parameter('AQ_ATOMIC_TAG_BITS',Bits), Align is 1<<Bits,
    parameter('AQ_CP',CP),
    format('declare i32 @aq_runtime_service(ptr, ~w, i32)~n',[W]),
    format('define void @aq_enter(ptr %regs, ptr %entry) {~n'),
    format('  call tailcc void %entry(ptr %regs)~n  ret void~n}~n'),
    forall(member(Name-Code,[aq_success-0,aq_failure-1]),
      format('define tailcc void @~w(ptr %regs) align ~d {~n  %rc = call i32 @aq_runtime_service(ptr %regs, ~w ~d, i32 5)~n  ret void~n}~n',
             [Name,Align,W,Code])),
    runtime_entries(Entries),
    forall(nth0(Action,Entries,Entry),
      (entry_symbol(Entry,Symbol),
       format('define tailcc void @~w(ptr %regs) align ~d {~n',[Symbol,Align]),
       % U0 supplies the live argument count, not a tagged Prolog term.
       parameter('AQ_U0',U0),
       format('  %args_p = getelementptr ~w, ptr %regs, ~w ~d~n',[W,W,U0]),
       format('  %args = load ~w, ptr %args_p, align ~d~n',[W,Bytes]),
       format('  %rc = call i32 @aq_runtime_service(ptr %regs, ~w %args, i32 ~d)~n',[W,Action]),
       format('  %ok = icmp eq i32 %rc, 0~n  br i1 %ok, label %resume, label %error~nresume:~n'),
       format('  %cpp = getelementptr ~w, ptr %regs, ~w ~d~n',[W,W,CP]),
       format('  %cp = load ~w, ptr %cpp, align ~d~n  %dest = inttoptr ~w %cp to ptr~n',[W,Bytes,W]),
       format('  musttail call tailcc void %dest(ptr %regs)~n  ret void~nerror:~n'),
       format('  %exit = call i32 @aq_runtime_service(ptr %regs, ~w 2, i32 5)~n  ret void~n}~n',[W]))).
