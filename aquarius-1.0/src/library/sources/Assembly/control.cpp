/*
 * library/sources/Assembly/control.cpp is part of Aquarius Prolog.
 *
 * Copyright (C) 1992-3 Ralph Clarke Haygood, Thomas W. Getzinger.
 */

#include "config.h"
#include "memory.h"

%
% This is the BAM code for '# call_compiled'/2. It is included for all
% platforms.
%

:- bam_input.

% '# call_compiled'(+Code, +Goal)
% :- mode('# call_compiled'(A,B),deref(B),(ground(A),rderef(A),compound(B)),
%	  true,n).

procedure('# call_compiled'/2).
	entry('# call_compiled'/2,2).
#if BAM_MODS
	switch(r(1),[tlst-l('# call_compiled'/2,3)],l('# call_compiled'/2,1)).
label(l('# call_compiled'/2,1)).
#else
	test(ne,tstr,r(1),l('# call_compiled'/2,3)).
#endif
	pragma(tag(r(1),tstr)).
	move([r(1)],r(u2)).
	ord(arity,r(u2),r(u2)).
	sub(nt,r(u2),1,r(u2)).
	adda(r(1),1,r(u1)).
	move(r(0),r(u0)).

	pragma(tag(r(u1),tstr)).
	deref([r(u1)+0],r(0)).
	jump(nt,eq,r(u2),0,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+1],r(1)).
	jump(nt,eq,r(u2),1,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+2],r(2)).
	jump(nt,eq,r(u2),2,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+3],r(3)).
	jump(nt,eq,r(u2),3,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+4],r(4)).
	jump(nt,eq,r(u2),4,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+5],r(5)).
	jump(nt,eq,r(u2),5,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+6],r(6)).
	jump(nt,eq,r(u2),6,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+7],r(7)).
	jump(nt,eq,r(u2),7,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+8],r(8)).
	jump(nt,eq,r(u2),8,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+9],r(9)).
	jump(nt,eq,r(u2),9,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+10],r(10)).
	jump(nt,eq,r(u2),10,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+11],r(11)).
	jump(nt,eq,r(u2),11,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+12],r(12)).
	jump(nt,eq,r(u2),12,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+13],r(13)).
	jump(nt,eq,r(u2),13,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+14],r(14)).
	jump(nt,eq,r(u2),14,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+15],r(15)).
	jump(nt,eq,r(u2),15,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+16],r(16)).
	jump(nt,eq,r(u2),16,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+17],r(17)).
	jump(nt,eq,r(u2),17,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+18],r(18)).
	jump(nt,eq,r(u2),18,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+19],r(19)).
	jump(nt,eq,r(u2),19,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+20],r(20)).
	jump(nt,eq,r(u2),20,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+21],r(21)).
	jump(nt,eq,r(u2),21,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+22],r(22)).
	jump(nt,eq,r(u2),22,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+23],r(23)).
	jump(nt,eq,r(u2),23,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+24],r(24)).
	jump(nt,eq,r(u2),24,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+25],r(25)).
	jump(nt,eq,r(u2),25,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+26],r(26)).
	jump(nt,eq,r(u2),26,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+27],r(27)).
	jump(nt,eq,r(u2),27,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+28],r(28)).
	jump(nt,eq,r(u2),28,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+29],r(29)).
	jump(nt,eq,r(u2),29,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+30],r(30)).
	jump(nt,eq,r(u2),30,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+31],r(31)).
	jump(nt,eq,r(u2),31,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+32],r(32)).
	jump(nt,eq,r(u2),32,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+33],r(33)).
	jump(nt,eq,r(u2),33,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+34],r(34)).
	jump(nt,eq,r(u2),34,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+35],r(35)).
	jump(nt,eq,r(u2),35,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+36],r(36)).
	jump(nt,eq,r(u2),36,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+37],r(37)).
	jump(nt,eq,r(u2),37,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+38],r(38)).
	jump(nt,eq,r(u2),38,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+39],r(39)).
	jump(nt,eq,r(u2),39,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+40],r(40)).
	jump(nt,eq,r(u2),40,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+41],r(41)).
	jump(nt,eq,r(u2),41,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+42],r(42)).
	jump(nt,eq,r(u2),42,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+43],r(43)).
	jump(nt,eq,r(u2),43,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+44],r(44)).
	jump(nt,eq,r(u2),44,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+45],r(45)).
	jump(nt,eq,r(u2),45,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+46],r(46)).
	jump(nt,eq,r(u2),46,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+47],r(47)).
	jump(nt,eq,r(u2),47,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+48],r(48)).
	jump(nt,eq,r(u2),48,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+49],r(49)).
	jump(nt,eq,r(u2),49,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+50],r(50)).
	jump(nt,eq,r(u2),50,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+51],r(51)).
	jump(nt,eq,r(u2),51,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+52],r(52)).
	jump(nt,eq,r(u2),52,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+53],r(53)).
	jump(nt,eq,r(u2),53,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+54],r(54)).
	jump(nt,eq,r(u2),54,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+55],r(55)).
	jump(nt,eq,r(u2),55,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+56],r(56)).
	jump(nt,eq,r(u2),56,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+57],r(57)).
	jump(nt,eq,r(u2),57,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+58],r(58)).
	jump(nt,eq,r(u2),58,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+59],r(59)).
	jump(nt,eq,r(u2),59,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+60],r(60)).
	jump(nt,eq,r(u2),60,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+61],r(61)).
	jump(nt,eq,r(u2),61,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+62],r(62)).
	jump(nt,eq,r(u2),62,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+63],r(63)).
	jump(nt,eq,r(u2),63,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+64],r(64)).
	jump(nt,eq,r(u2),64,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+65],r(65)).
	jump(nt,eq,r(u2),65,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+66],r(66)).
	jump(nt,eq,r(u2),66,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+67],r(67)).
	jump(nt,eq,r(u2),67,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+68],r(68)).
	jump(nt,eq,r(u2),68,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+69],r(69)).
	jump(nt,eq,r(u2),69,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+70],r(70)).
	jump(nt,eq,r(u2),70,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+71],r(71)).
	jump(nt,eq,r(u2),71,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+72],r(72)).
	jump(nt,eq,r(u2),72,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+73],r(73)).
	jump(nt,eq,r(u2),73,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+74],r(74)).
	jump(nt,eq,r(u2),74,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+75],r(75)).
	jump(nt,eq,r(u2),75,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+76],r(76)).
	jump(nt,eq,r(u2),76,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+77],r(77)).
	jump(nt,eq,r(u2),77,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+78],r(78)).
	jump(nt,eq,r(u2),78,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+79],r(79)).
	jump(nt,eq,r(u2),79,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+80],r(80)).
	jump(nt,eq,r(u2),80,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+81],r(81)).
	jump(nt,eq,r(u2),81,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+82],r(82)).
	jump(nt,eq,r(u2),82,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+83],r(83)).
	jump(nt,eq,r(u2),83,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+84],r(84)).
	jump(nt,eq,r(u2),84,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+85],r(85)).
	jump(nt,eq,r(u2),85,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+86],r(86)).
	jump(nt,eq,r(u2),86,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+87],r(87)).
	jump(nt,eq,r(u2),87,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+88],r(88)).
	jump(nt,eq,r(u2),88,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+89],r(89)).
	jump(nt,eq,r(u2),89,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+90],r(90)).
	jump(nt,eq,r(u2),90,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+91],r(91)).
	jump(nt,eq,r(u2),91,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+92],r(92)).
	jump(nt,eq,r(u2),92,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+93],r(93)).
	jump(nt,eq,r(u2),93,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+94],r(94)).
	jump(nt,eq,r(u2),94,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+95],r(95)).
	jump(nt,eq,r(u2),95,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+96],r(96)).
	jump(nt,eq,r(u2),96,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+97],r(97)).
	jump(nt,eq,r(u2),97,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+98],r(98)).
	jump(nt,eq,r(u2),98,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+99],r(99)).
	jump(nt,eq,r(u2),99,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+100],r(100)).
	jump(nt,eq,r(u2),100,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+101],r(101)).
	jump(nt,eq,r(u2),101,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+102],r(102)).
	jump(nt,eq,r(u2),102,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+103],r(103)).
	jump(nt,eq,r(u2),103,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+104],r(104)).
	jump(nt,eq,r(u2),104,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+105],r(105)).
	jump(nt,eq,r(u2),105,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+106],r(106)).
	jump(nt,eq,r(u2),106,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+107],r(107)).
	jump(nt,eq,r(u2),107,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+108],r(108)).
	jump(nt,eq,r(u2),108,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+109],r(109)).
	jump(nt,eq,r(u2),109,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+110],r(110)).
	jump(nt,eq,r(u2),110,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+111],r(111)).
	jump(nt,eq,r(u2),111,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+112],r(112)).
	jump(nt,eq,r(u2),112,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+113],r(113)).
	jump(nt,eq,r(u2),113,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+114],r(114)).
	jump(nt,eq,r(u2),114,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+115],r(115)).
	jump(nt,eq,r(u2),115,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+116],r(116)).
	jump(nt,eq,r(u2),116,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+117],r(117)).
	jump(nt,eq,r(u2),117,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+118],r(118)).
	jump(nt,eq,r(u2),118,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+119],r(119)).
	jump(nt,eq,r(u2),119,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+120],r(120)).
	jump(nt,eq,r(u2),120,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+121],r(121)).
	jump(nt,eq,r(u2),121,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+122],r(122)).
	jump(nt,eq,r(u2),122,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+123],r(123)).
	jump(nt,eq,r(u2),123,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+124],r(124)).
	jump(nt,eq,r(u2),124,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+125],r(125)).
	jump(nt,eq,r(u2),125,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+126],r(126)).
	jump(nt,eq,r(u2),126,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+127],r(127)).
	jump(nt,eq,r(u2),127,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+128],r(128)).
	jump(nt,eq,r(u2),128,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+129],r(129)).
	jump(nt,eq,r(u2),129,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+130],r(130)).
	jump(nt,eq,r(u2),130,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+131],r(131)).
	jump(nt,eq,r(u2),131,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+132],r(132)).
	jump(nt,eq,r(u2),132,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+133],r(133)).
	jump(nt,eq,r(u2),133,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+134],r(134)).
	jump(nt,eq,r(u2),134,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+135],r(135)).
	jump(nt,eq,r(u2),135,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+136],r(136)).
	jump(nt,eq,r(u2),136,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+137],r(137)).
	jump(nt,eq,r(u2),137,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+138],r(138)).
	jump(nt,eq,r(u2),138,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+139],r(139)).
	jump(nt,eq,r(u2),139,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+140],r(140)).
	jump(nt,eq,r(u2),140,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+141],r(141)).
	jump(nt,eq,r(u2),141,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+142],r(142)).
	jump(nt,eq,r(u2),142,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+143],r(143)).
	jump(nt,eq,r(u2),143,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+144],r(144)).
	jump(nt,eq,r(u2),144,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+145],r(145)).
	jump(nt,eq,r(u2),145,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+146],r(146)).
	jump(nt,eq,r(u2),146,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+147],r(147)).
	jump(nt,eq,r(u2),147,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+148],r(148)).
	jump(nt,eq,r(u2),148,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+149],r(149)).
	jump(nt,eq,r(u2),149,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+150],r(150)).
	jump(nt,eq,r(u2),150,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+151],r(151)).
	jump(nt,eq,r(u2),151,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+152],r(152)).
	jump(nt,eq,r(u2),152,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+153],r(153)).
	jump(nt,eq,r(u2),153,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+154],r(154)).
	jump(nt,eq,r(u2),154,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+155],r(155)).
	jump(nt,eq,r(u2),155,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+156],r(156)).
	jump(nt,eq,r(u2),156,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+157],r(157)).
	jump(nt,eq,r(u2),157,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+158],r(158)).
	jump(nt,eq,r(u2),158,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+159],r(159)).
	jump(nt,eq,r(u2),159,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+160],r(160)).
	jump(nt,eq,r(u2),160,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+161],r(161)).
	jump(nt,eq,r(u2),161,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+162],r(162)).
	jump(nt,eq,r(u2),162,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+163],r(163)).
	jump(nt,eq,r(u2),163,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+164],r(164)).
	jump(nt,eq,r(u2),164,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+165],r(165)).
	jump(nt,eq,r(u2),165,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+166],r(166)).
	jump(nt,eq,r(u2),166,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+167],r(167)).
	jump(nt,eq,r(u2),167,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+168],r(168)).
	jump(nt,eq,r(u2),168,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+169],r(169)).
	jump(nt,eq,r(u2),169,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+170],r(170)).
	jump(nt,eq,r(u2),170,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+171],r(171)).
	jump(nt,eq,r(u2),171,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+172],r(172)).
	jump(nt,eq,r(u2),172,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+173],r(173)).
	jump(nt,eq,r(u2),173,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+174],r(174)).
	jump(nt,eq,r(u2),174,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+175],r(175)).
	jump(nt,eq,r(u2),175,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+176],r(176)).
	jump(nt,eq,r(u2),176,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+177],r(177)).
	jump(nt,eq,r(u2),177,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+178],r(178)).
	jump(nt,eq,r(u2),178,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+179],r(179)).
	jump(nt,eq,r(u2),179,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+180],r(180)).
	jump(nt,eq,r(u2),180,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+181],r(181)).
	jump(nt,eq,r(u2),181,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+182],r(182)).
	jump(nt,eq,r(u2),182,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+183],r(183)).
	jump(nt,eq,r(u2),183,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+184],r(184)).
	jump(nt,eq,r(u2),184,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+185],r(185)).
	jump(nt,eq,r(u2),185,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+186],r(186)).
	jump(nt,eq,r(u2),186,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+187],r(187)).
	jump(nt,eq,r(u2),187,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+188],r(188)).
	jump(nt,eq,r(u2),188,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+189],r(189)).
	jump(nt,eq,r(u2),189,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+190],r(190)).
	jump(nt,eq,r(u2),190,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+191],r(191)).
	jump(nt,eq,r(u2),191,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+192],r(192)).
	jump(nt,eq,r(u2),192,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+193],r(193)).
	jump(nt,eq,r(u2),193,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+194],r(194)).
	jump(nt,eq,r(u2),194,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+195],r(195)).
	jump(nt,eq,r(u2),195,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+196],r(196)).
	jump(nt,eq,r(u2),196,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+197],r(197)).
	jump(nt,eq,r(u2),197,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+198],r(198)).
	jump(nt,eq,r(u2),198,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+199],r(199)).
	jump(nt,eq,r(u2),199,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+200],r(200)).
	jump(nt,eq,r(u2),200,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+201],r(201)).
	jump(nt,eq,r(u2),201,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+202],r(202)).
	jump(nt,eq,r(u2),202,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+203],r(203)).
	jump(nt,eq,r(u2),203,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+204],r(204)).
	jump(nt,eq,r(u2),204,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+205],r(205)).
	jump(nt,eq,r(u2),205,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+206],r(206)).
	jump(nt,eq,r(u2),206,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+207],r(207)).
	jump(nt,eq,r(u2),207,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+208],r(208)).
	jump(nt,eq,r(u2),208,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+209],r(209)).
	jump(nt,eq,r(u2),209,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+210],r(210)).
	jump(nt,eq,r(u2),210,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+211],r(211)).
	jump(nt,eq,r(u2),211,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+212],r(212)).
	jump(nt,eq,r(u2),212,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+213],r(213)).
	jump(nt,eq,r(u2),213,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+214],r(214)).
	jump(nt,eq,r(u2),214,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+215],r(215)).
	jump(nt,eq,r(u2),215,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+216],r(216)).
	jump(nt,eq,r(u2),216,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+217],r(217)).
	jump(nt,eq,r(u2),217,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+218],r(218)).
	jump(nt,eq,r(u2),218,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+219],r(219)).
	jump(nt,eq,r(u2),219,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+220],r(220)).
	jump(nt,eq,r(u2),220,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+221],r(221)).
	jump(nt,eq,r(u2),221,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+222],r(222)).
	jump(nt,eq,r(u2),222,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+223],r(223)).
	jump(nt,eq,r(u2),223,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+224],r(224)).
	jump(nt,eq,r(u2),224,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+225],r(225)).
	jump(nt,eq,r(u2),225,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+226],r(226)).
	jump(nt,eq,r(u2),226,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+227],r(227)).
	jump(nt,eq,r(u2),227,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+228],r(228)).
	jump(nt,eq,r(u2),228,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+229],r(229)).
	jump(nt,eq,r(u2),229,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+230],r(230)).
	jump(nt,eq,r(u2),230,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+231],r(231)).
	jump(nt,eq,r(u2),231,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+232],r(232)).
	jump(nt,eq,r(u2),232,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+233],r(233)).
	jump(nt,eq,r(u2),233,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+234],r(234)).
	jump(nt,eq,r(u2),234,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+235],r(235)).
	jump(nt,eq,r(u2),235,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+236],r(236)).
	jump(nt,eq,r(u2),236,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+237],r(237)).
	jump(nt,eq,r(u2),237,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+238],r(238)).
	jump(nt,eq,r(u2),238,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+239],r(239)).
	jump(nt,eq,r(u2),239,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+240],r(240)).
	jump(nt,eq,r(u2),240,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+241],r(241)).
	jump(nt,eq,r(u2),241,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+242],r(242)).
	jump(nt,eq,r(u2),242,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+243],r(243)).
	jump(nt,eq,r(u2),243,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+244],r(244)).
	jump(nt,eq,r(u2),244,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+245],r(245)).
	jump(nt,eq,r(u2),245,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+246],r(246)).
	jump(nt,eq,r(u2),246,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+247],r(247)).
	jump(nt,eq,r(u2),247,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+248],r(248)).
	jump(nt,eq,r(u2),248,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+249],r(249)).
	jump(nt,eq,r(u2),249,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+250],r(250)).
	jump(nt,eq,r(u2),250,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+251],r(251)).
	jump(nt,eq,r(u2),251,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+252],r(252)).
	jump(nt,eq,r(u2),252,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+253],r(253)).
	jump(nt,eq,r(u2),253,l('# call_compiled'/2,2)).
	pragma(tag(r(u1),tstr)).
	deref([r(u1)+254],r(254)).

label(l('# call_compiled'/2,2)).
	jump_ind(r(u0)).

label(l('# call_compiled'/2,3)).
	move(r(0),r(u0)).
	pragma(tag(r(1),tlst)).
	deref([r(1)+0],r(0)).
	pragma(tag(r(1),tlst)).
	deref([r(1)+1],r(1)).
	jump_ind(r(u0)).


% '@ abort'/0 is the low-level handler for abort/0.  It either cleans things
% up and returns to the interpreter (if we're running under it), or it jumps to
% global failure,

% :- mode('@ abort',true,true,true,n).

#if SPARC
:- intermediate_input.

procedure('@ abort'/0).
	sethi(hi('_OffboardRegisters'), offboard_registers).
	or(lo('_OffboardRegisters'), offboard_registers, offboard_registers).

	ld([&(top_level_b)], b).

	cmp(b, tint^0).
	bne(1/f).
	sethi(hi('_globalFailure0'), t(0)).
	jmp(t(0)+lo('_globalFailure0')).
	nop.

label(1).
	% Following should be double load
	ld([b-word(CHOICE_POINT_H_OFFSET)], h).
	ld([b-word(CHOICE_POINT_TR_OFFSET)], tr).
	ld([b-word(CHOICE_POINT_E_OFFSET)], e).
# if SDA
	ld([b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)], t(0)).
	st(t(0), [&(sda_queue_next)]).
# endif
# if GC
	mov(zero, overflow).
	mov(1, t(1)).
	st(t(1), [&(prolog_context)]).
# endif

	call('$ reset'/0).
	mov(h, hb).

	ld([b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)], t(0)).

	jmp(t(0)).
	ld([b-word(CHOICE_POINT_CP_OFFSET)], cp).
#endif

#if MC68020
:- intermediate_input.

procedure('@ abort'/0).
	lea('_OffboardRegisters',offboard_registers).

	movl([&(top_level_b)],b).

	cmpl(tint^0,b).
	jne(1/f).

	jmp('_globalFailure0').

label(1).
	movl([b-word(CHOICE_POINT_TR_OFFSET)],tr).
	movl([b-word(CHOICE_POINT_E_OFFSET)],e).
# if SDA
	movl([b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)],[&(sda_queue_next)]).
# endif
	movl([b-word(CHOICE_POINT_H_OFFSET)],h).
	movl(h,hb).

# if GC
	movl(0,overflow).

	movl(1,[&(prolog_context)]).
# endif

	lea(2/f,cp).
	jmp('$ reset'/0).
label(2).

	movl([b-word(CHOICE_POINT_CP_OFFSET)],cp).

	movl([b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)],at(0)).
	jmp([at(0)]).
#endif

#if MIPS
:- intermediate_input.

procedure('@ abort'/0).
	la(offboard_registers,'OffboardRegisters').

	lw(b,&(top_level_b)).

	bne(b,tint^0,1/f).

	j(globalFailure0).

label(1).
	li(tag(tlst),tlst).
	li(tag(tstr),tstr).
	li(tag(tflt),tflt).
	li(tag(tint),tint).
	li(tag(tatm),tatm).



	lw(tr,b-word(CHOICE_POINT_TR_OFFSET)).
	lw(e,b-word(CHOICE_POINT_E_OFFSET)).
# if SDA
	lw(sda_queue_next,b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)).
# endif
	lw(h,b-word(CHOICE_POINT_H_OFFSET)).
	move(hb,h).
# if GC
	li(overflow,0).

	li(t(0),1).
	sw(t(0),&(prolog_context)).
# endif
	jal('$ reset'/0).

	lw(cp,b-word(CHOICE_POINT_CP_OFFSET)).

	lw(t(2),b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)).
	j(t(2)).
#endif

#if PARISC
:- intermediate_input.

procedure('@ abort'/0).
	ldil(left('_OffboardRegisters'), t(0)).
	ldo(t(0)+right('_OffboardRegisters'), offboard_registers).

	ldw([&(top_level_b)], b).

	'comib,<>'(tint^0, b, 1/f).
	nop.

	b('_globalFailure0').
	nop.

label(1).
	ldw([b-word(CHOICE_POINT_TR_OFFSET)], tr).
	ldw([b-word(CHOICE_POINT_E_OFFSET)], e).
#if SDA
	ldw([b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)], t(0)).
	stw(t(0), [&(sda_queue_next)]).
#endif
	ldw([b-word(CHOICE_POINT_H_OFFSET)], h).
	copy(h, hb).

#if GC
	copy(zero, overflow).

	ldi(1, t(0)).
	stw(t(0), [&(prolog_context)]).
#endif

	bl('$ reset'/0, cp).
	nop.

	ldw([b-word(CHOICE_POINT_CP_OFFSET)], cp).

	ldw([b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)], t(0)).
	bv(t(0)).
	nop.
#endif

#if VLSI_BAM
:- intermediate_input.

/* Nothing here yet */
#endif


% '@ halt'/0 is the low-level handler for halt/0.  It jumps to globalSuccess0.

% :- mode('@ halt',true,true,true,n).

#if SPARC
:- intermediate_input.

procedure('@ halt'/0).
	sethi(hi('_globalSuccess0'), t(0)).
	jmp(t(0)+lo('_globalSuccess0')).
	nop.
#endif

#if MC68020
:- intermediate_input.

procedure('@ halt'/0).
	jmp('_globalSuccess0').
#endif

#if MIPS
:- intermediate_input.

procedure('@ halt'/0).
	j(globalSuccess0).
#endif

#if PARISC
:- intermediate_input.

procedure('@ halt'/0).
	b('_globalSuccess0').
	nop.
#endif

#if VLSI_BAM
:- intermediate_input.

% This is SPARC code to be translated to VLSI-BAM code

% procedure('@ abort'/0).
%	sethi(hi('_OffboardRegisters'), offboard_registers).
%	or(lo('_OffboardRegisters'), offboard_registers, offboard_registers).

%	ld([&(top_level_b)], b).

%	cmp(b, tint^0).
%	bne(1/f).
%	sethi(hi('_globalFailure0'), t(0)).
%	jmp(t(0)+lo('_globalFailure0')).
%	nop.

% label(1).
%	% Following should be double load
%	ld([b-word(CHOICE_POINT_H_OFFSET)], h).
%%	ld([b-word(CHOICE_POINT_TR_OFFSET)], tr).
%	ld([b-word(CHOICE_POINT_E_OFFSET)], e).
%# if SDA
%	ld([b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)], t(0)).
%	st(t(0), [&(sda_queue_next)]).
% # endif
% # if GC
%	mov(zero, overflow).
%	mov(1, t(1)).
%	st(t(1), [&(prolog_context)]).
% # endif

%	call('$ reset'/0).
%	mov(h, hb).

%	ld([b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)], t(0)).

%	jmp(t(0)).
%	ld([b-word(CHOICE_POINT_CP_OFFSET)], cp).

procedure('@ abort'/0).
label(l(1)).
	% set offboard_registers to '_OffboardRegisters
	rd(pc,t(0)).
	addi(t(0),l(2)-l(1),t(0)).
	ld(t(0)+0,offboard_registers).

	ld(&(top_level_b), b)
	cmp(neq, b, tint^0).
	bt(1/f).

	% set t(0) to '_gloabalFailure0' and jump there
label(l(3)).
	rd(pc,t(1)).
	addi(t(1),l(4)-l(3),t(1)).
	ld(t(1)+0,t(0)).
	jmpr(t(0)+0).

label(1).
	% Following should be double load
	ld(b-word(CHOICE_POINT_H_OFFSET), h).
	ld(b-word(CHOICE_POINT_TR_OFFSET), tr).
	ld(b-word(CHOICE_POINT_E_OFFSET), e).

#if SDA
	ld([b-word(CHOICE_POINT_SDA_QUEUE_NEXT_OFFSET)], t(0)).
	st(t(0), &(sda_queue_next)).
#endif
#if GC
	mov(zero, overflow).
	mov(1, t(1)).
	st(t(1), &(prolog_context)).
#endif
	call('$ reset'/0).
	mov(h, hb).

	ld([b-word(CHOICE_POINT_RETRY_ADDRESS_OFFSET)], t(0)).

	ld([b-word(CHOICE_POINT_CP_OFFSET)], cp).
	jmpr(t(0)+0).

label(l(2)).
	word('_Offboard_Registers');
label(l(4)).
	word('_globalFailure0');

#endif
