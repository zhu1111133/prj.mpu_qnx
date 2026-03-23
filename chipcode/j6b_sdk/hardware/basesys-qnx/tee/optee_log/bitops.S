
#include "asm.S"

/*void clear_bit(int nr, volatile unsigned long *p);*/
FUNC clear_bit , :

	and	w3, w0, #63		// Get bit offset
	eor	w0, w0, w3		// Clear low bits
	mov	x2, #1
	add	x1, x1, x0, lsr #3	// Get word offset
	prfm	pstl1strm, [x1]
	lsl	x3, x2, x3		// Create mask

1:	ldaxr	x2, [x1]
	bic x2, x2, x3
	stxr	w0, x2, [x1]
	cbnz	w0, 1b

	ret
END_FUNC clear_bit

/*int test_and_set_bit(int nr, volatile unsigned long *p);*/
FUNC test_and_set_bit , :
	and	w3, w0, #63		// Get bit offset
	eor	w0, w0, w3		// Clear low bits
	mov	x2, #1
	add	x1, x1, x0, lsr #3	// Get word offset
	prfm	pstl1strm, [x1]
	lsl	x4, x2, x3		// Create mask

1:	ldaxr	x2, [x1]
	lsr	x0, x2, x3
	orr	x2, x2, x4
	stxr	w5, x2, [x1]
	cbnz	w5, 1b
	dmb	ish

	and	x0, x0, #1
	ret
END_FUNC test_and_set_bit

