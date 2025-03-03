# VFC - CORE
## Atomic
### Implementation details
- Load

Processor| Compiler | Relaxed   |Consume    |Acquire    | Seq Cst
---------|----------|-----------|-----------|-----------|----------------
ARMv7   | gcc 4.8   | ldr	    | ldr; dmb	| ldr; dmb	| dmb; ldr; dmb
	    | P. Sewell | ldr	    |ldr; dmb	| ldr; dmb	| ldr; dmb  *(alt ppc style, lower performance: dmb; ldr; dmb)*
	    | Volkov    | ldr	    | -- 	    | --		| ldr; dmb
	    | ARM Cookbook	|?	    |?	        | ?			| ldr; dmb
	    | W. Deacon	|           |           | ldr; dmb  | ldr, dmb
ARMv8 64| gcc 4.8   | ldr	    | ldr; dmb	| ldar		| ldar
	    | P. Sewell | ldr	    | ldar   	| ldar		| ldar
	    | Volkov	| ldr	    | --    	| --		| ldar
	    | ARM Whitepaper |      |           | ldar      | ldar
	    | W. Deacon |           |           | ldar		| ldar
PPC	    | P. Sewell	| ld	    | ld; cmp; bc; isync | ld; cmp; bc; isync | hwsync; ld; cmp; bc; isync
x86	    | gcc 5.3	| mov	    | mov; CB	| mov; CB   | mov; CB
	    | vc++ 2015	| mov	    | mov; CB	| mov; CB   | mov; CB
	    | P. Sewell	| mov	    | mov	    | mov		| mov
Tricore	| ghc       | ld        | ld        | ld        | ld
RH850	| ghc	    | ld.w	    | ld.w	    | ld.w		| ld.w; syncq

- Store

Processor| Compiler | Relaxed       | Release       | Seq Cst
---------|----------|---------------|---------------|-------------------
ARMv7   | gcc 4.8   | dmb; str; dmb	| dmb; str; dmb | dmb; str; dmb
	    | P. Sewell | str		    | dmb; str	    | dmb; str; dmb  *(alt ppc style: dmb; str)*
	    | Volkov    | str	        | --		    | dmb; str; dmb
	    | ARM Cookbook| ?		    | ?		        | dmb[st]; str
	    | W. Deacon	|               | dmb; str      | dmb; str; dmb
ARMv8 64| gcc 4.8   | stlr	        | stlr		    | stlr
	    | P. Sewell | str	        | stlr		    | stlr
	    | Volkov	| str	        | --		    | stlr
	    | ARM Whitepaper |          | stlr  	    | stlr
	    | W. Deacon |               | stlr		    | stlr
PPC	    | P. Sewell	| st		    | lwsync; st    | hwsync; st
x86	    | gcc 5.3	| mov; mfence   | CB; mov; mfence | mov; mfence
	    | vc++ 2015	| mov;	        | CB; mov       | mov; mfence
	    | P. Sewell	| mov	        | mov		    | mov; mfence
Tricore	| ghc       | st.x	        | dsync; st.x; dsync; isync	 | dsync; st.x; dsync; isync
RH850	| ghc	    | st.w	        | syncm; st.w   |Syncm; st.w; Syncm

### Usefull links
- [Implementing the C11 memory model for ARM processors](http://www.willdeacon.ukfsn.org/bitbucket/c11/slides.pdf)
- [Barrier Litmus Tests and Cookbook](http://infocenter.arm.com/help/topic/com.arm.doc.genc007826/Barrier_Litmus_Tests_and_Cookbook_A08.pdf)
- [C/C++11 mappings to processors](https://www.cl.cam.ac.uk/~pes20/cpp/cpp0xmappings.html)

### Architecture mapping to C11 memory models (Deacon)
Arch	| Relaxed	| Acq + Rel	| Seq Cst
--------|-----------|-----------|--------
x86	    | +	        | +	        | -
ARMv7	| =	        | -	        | -
PPC	    | =	        | -	        | -
ia64	| +	        | =	        | -
ARMv8	| =	        | +-	    | =
