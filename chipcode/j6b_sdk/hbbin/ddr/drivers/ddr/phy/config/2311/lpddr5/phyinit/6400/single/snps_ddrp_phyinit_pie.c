/**
 * @file        snps_ddrp_phyinit_pie.c
 * @brief       Provide parameters used by ddr phy
 * @details     Provide parameters used by ddr phy
 * @version     v1.0.0
 * @copyright   Copyright (C) Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>
#include <common/sys_common.h>
#include <snps_ddr.h>
#include <drivers/ddr/ddr_para.h>
#include "snps_phy_api.h"

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/

/*********************************************************************
 *************************** Global Variable  ************************
 *********************************************************************/
static uint32_t phyinit_pie_offset[] = {
	0x082000, /* 041000 * 2 */
	0x082002, /* 041001 * 2 */
	0x082004, /* 041002 * 2 */
	0x082006, /* 041003 * 2 */
	0x082008, /* 041004 * 2 */
	0x08200a, /* 041005 * 2 */
	0x08200c, /* 041006 * 2 */
	0x08200e, /* 041007 * 2 */
	0x082710, /* 041388 * 2 */
	0x082712, /* 041389 * 2 */
	0x082714, /* 04138a * 2 */
	0x082716, /* 04138b * 2 */
	0x082718, /* 04138c * 2 */
	0x08271a, /* 04138d * 2 */
	0x08271c, /* 04138e * 2 */
	0x08271e, /* 04138f * 2 */
	0x082720, /* 041390 * 2 */
	0x082722, /* 041391 * 2 */
	0x082724, /* 041392 * 2 */
	0x082726, /* 041393 * 2 */
	0x082728, /* 041394 * 2 */
	0x08272a, /* 041395 * 2 */
	0x08272c, /* 041396 * 2 */
	0x08272e, /* 041397 * 2 */
	0x082730, /* 041398 * 2 */
	0x082732, /* 041399 * 2 */
	0x082734, /* 04139a * 2 */
	0x082736, /* 04139b * 2 */
	0x082738, /* 04139c * 2 */
	0x08273a, /* 04139d * 2 */
	0x08273c, /* 04139e * 2 */
	0x08273e, /* 04139f * 2 */
	0x082740, /* 0413a0 * 2 */
	0x082742, /* 0413a1 * 2 */
	0x082744, /* 0413a2 * 2 */
	0x082746, /* 0413a3 * 2 */
	0x082748, /* 0413a4 * 2 */
	0x08274a, /* 0413a5 * 2 */
	0x08274c, /* 0413a6 * 2 */
	0x08274e, /* 0413a7 * 2 */
	0x082750, /* 0413a8 * 2 */
	0x082752, /* 0413a9 * 2 */
	0x082754, /* 0413aa * 2 */
	0x082756, /* 0413ab * 2 */
	0x082758, /* 0413ac * 2 */
	0x08275a, /* 0413ad * 2 */
	0x08275c, /* 0413ae * 2 */
	0x08275e, /* 0413af * 2 */
	0x082760, /* 0413b0 * 2 */
	0x082762, /* 0413b1 * 2 */
	0x082764, /* 0413b2 * 2 */
	0x082766, /* 0413b3 * 2 */
	0x082768, /* 0413b4 * 2 */
	0x08276a, /* 0413b5 * 2 */
	0x08276c, /* 0413b6 * 2 */
	0x08276e, /* 0413b7 * 2 */
	0x082770, /* 0413b8 * 2 */
	0x082772, /* 0413b9 * 2 */
	0x082774, /* 0413ba * 2 */
	0x082776, /* 0413bb * 2 */
	0x082778, /* 0413bc * 2 */
	0x08277a, /* 0413bd * 2 */
	0x08277c, /* 0413be * 2 */
	0x08277e, /* 0413bf * 2 */
	0x082780, /* 0413c0 * 2 */
	0x082782, /* 0413c1 * 2 */
	0x082784, /* 0413c2 * 2 */
	0x082786, /* 0413c3 * 2 */
	0x082788, /* 0413c4 * 2 */
	0x08278a, /* 0413c5 * 2 */
	0x08278c, /* 0413c6 * 2 */
	0x08278e, /* 0413c7 * 2 */
	0x082790, /* 0413c8 * 2 */
	0x082792, /* 0413c9 * 2 */
	0x082794, /* 0413ca * 2 */
	0x082796, /* 0413cb * 2 */
	0x082798, /* 0413cc * 2 */
	0x08279a, /* 0413cd * 2 */
	0x08279c, /* 0413ce * 2 */
	0x08279e, /* 0413cf * 2 */
	0x0827a0, /* 0413d0 * 2 */
	0x0827a2, /* 0413d1 * 2 */
	0x0827a4, /* 0413d2 * 2 */
	0x0827a6, /* 0413d3 * 2 */
	0x0827a8, /* 0413d4 * 2 */
	0x0827aa, /* 0413d5 * 2 */
	0x0827ac, /* 0413d6 * 2 */
	0x0827ae, /* 0413d7 * 2 */
	0x0827b0, /* 0413d8 * 2 */
	0x0827b2, /* 0413d9 * 2 */
	0x0827b4, /* 0413da * 2 */
	0x0827b6, /* 0413db * 2 */
	0x0827b8, /* 0413dc * 2 */
	0x0827ba, /* 0413dd * 2 */
	0x0827bc, /* 0413de * 2 */
	0x0827be, /* 0413df * 2 */
	0x0827c0, /* 0413e0 * 2 */
	0x0827c2, /* 0413e1 * 2 */
	0x0827c4, /* 0413e2 * 2 */
	0x0827c6, /* 0413e3 * 2 */
	0x0827c8, /* 0413e4 * 2 */
	0x0827ca, /* 0413e5 * 2 */
	0x0827cc, /* 0413e6 * 2 */
	0x0827ce, /* 0413e7 * 2 */
	0x0827d0, /* 0413e8 * 2 */
	0x0827d2, /* 0413e9 * 2 */
	0x0827d4, /* 0413ea * 2 */
	0x0827d6, /* 0413eb * 2 */
	0x0827d8, /* 0413ec * 2 */
	0x0827da, /* 0413ed * 2 */
	0x0827dc, /* 0413ee * 2 */
	0x0827de, /* 0413ef * 2 */
	0x0827e0, /* 0413f0 * 2 */
	0x0827e2, /* 0413f1 * 2 */
	0x0827e4, /* 0413f2 * 2 */
	0x0827e6, /* 0413f3 * 2 */
	0x0827e8, /* 0413f4 * 2 */
	0x0827ea, /* 0413f5 * 2 */
	0x0827ec, /* 0413f6 * 2 */
	0x0827ee, /* 0413f7 * 2 */
	0x0827f0, /* 0413f8 * 2 */
	0x0827f2, /* 0413f9 * 2 */
	0x0827f4, /* 0413fa * 2 */
	0x0827f6, /* 0413fb * 2 */
	0x0827f8, /* 0413fc * 2 */
	0x0827fa, /* 0413fd * 2 */
	0x0827fc, /* 0413fe * 2 */
	0x0827fe, /* 0413ff * 2 */
	0x082800, /* 041400 * 2 */
	0x082802, /* 041401 * 2 */
	0x082804, /* 041402 * 2 */
	0x082806, /* 041403 * 2 */
	0x082808, /* 041404 * 2 */
	0x08280a, /* 041405 * 2 */
	0x08280c, /* 041406 * 2 */
	0x08280e, /* 041407 * 2 */
	0x082810, /* 041408 * 2 */
	0x082812, /* 041409 * 2 */
	0x082814, /* 04140a * 2 */
	0x082816, /* 04140b * 2 */
	0x082818, /* 04140c * 2 */
	0x08281a, /* 04140d * 2 */
	0x08281c, /* 04140e * 2 */
	0x08281e, /* 04140f * 2 */
	0x082820, /* 041410 * 2 */
	0x082822, /* 041411 * 2 */
	0x082824, /* 041412 * 2 */
	0x082826, /* 041413 * 2 */
	0x082828, /* 041414 * 2 */
	0x08282a, /* 041415 * 2 */
	0x08282c, /* 041416 * 2 */
	0x08282e, /* 041417 * 2 */
	0x082830, /* 041418 * 2 */
	0x082832, /* 041419 * 2 */
	0x082834, /* 04141a * 2 */
	0x082836, /* 04141b * 2 */
	0x082838, /* 04141c * 2 */
	0x08283a, /* 04141d * 2 */
	0x08283c, /* 04141e * 2 */
	0x08283e, /* 04141f * 2 */
	0x082840, /* 041420 * 2 */
	0x082842, /* 041421 * 2 */
	0x082844, /* 041422 * 2 */
	0x082846, /* 041423 * 2 */
	0x082848, /* 041424 * 2 */
	0x08284a, /* 041425 * 2 */
	0x08284c, /* 041426 * 2 */
	0x08284e, /* 041427 * 2 */
	0x082850, /* 041428 * 2 */
	0x082852, /* 041429 * 2 */
	0x082854, /* 04142a * 2 */
	0x082856, /* 04142b * 2 */
	0x082858, /* 04142c * 2 */
	0x08285a, /* 04142d * 2 */
	0x08285c, /* 04142e * 2 */
	0x08285e, /* 04142f * 2 */
	0x082860, /* 041430 * 2 */
	0x082862, /* 041431 * 2 */
	0x082864, /* 041432 * 2 */
	0x082866, /* 041433 * 2 */
	0x082868, /* 041434 * 2 */
	0x08286a, /* 041435 * 2 */
	0x08286c, /* 041436 * 2 */
	0x08286e, /* 041437 * 2 */
	0x082870, /* 041438 * 2 */
	0x082872, /* 041439 * 2 */
	0x082874, /* 04143a * 2 */
	0x082876, /* 04143b * 2 */
	0x082878, /* 04143c * 2 */
	0x08287a, /* 04143d * 2 */
	0x08287c, /* 04143e * 2 */
	0x08287e, /* 04143f * 2 */
	0x082880, /* 041440 * 2 */
	0x082882, /* 041441 * 2 */
	0x082884, /* 041442 * 2 */
	0x082886, /* 041443 * 2 */
	0x082888, /* 041444 * 2 */
	0x08288a, /* 041445 * 2 */
	0x08288c, /* 041446 * 2 */
	0x08288e, /* 041447 * 2 */
	0x082890, /* 041448 * 2 */
	0x082892, /* 041449 * 2 */
	0x082894, /* 04144a * 2 */
	0x082896, /* 04144b * 2 */
	0x082898, /* 04144c * 2 */
	0x08289a, /* 04144d * 2 */
	0x08289c, /* 04144e * 2 */
	0x08289e, /* 04144f * 2 */
	0x0828a0, /* 041450 * 2 */
	0x0828a2, /* 041451 * 2 */
	0x0828a4, /* 041452 * 2 */
	0x0828a6, /* 041453 * 2 */
	0x0828a8, /* 041454 * 2 */
	0x0828aa, /* 041455 * 2 */
	0x0828ac, /* 041456 * 2 */
	0x0828ae, /* 041457 * 2 */
	0x0828b0, /* 041458 * 2 */
	0x0828b2, /* 041459 * 2 */
	0x0828b4, /* 04145a * 2 */
	0x0828b6, /* 04145b * 2 */
	0x0828b8, /* 04145c * 2 */
	0x0828ba, /* 04145d * 2 */
	0x0828bc, /* 04145e * 2 */
	0x0828be, /* 04145f * 2 */
	0x0828c0, /* 041460 * 2 */
	0x0828c2, /* 041461 * 2 */
	0x0828c4, /* 041462 * 2 */
	0x0828c6, /* 041463 * 2 */
	0x0828c8, /* 041464 * 2 */
	0x0828ca, /* 041465 * 2 */
	0x0828cc, /* 041466 * 2 */
	0x0828ce, /* 041467 * 2 */
	0x0828d0, /* 041468 * 2 */
	0x0828d2, /* 041469 * 2 */
	0x0828d4, /* 04146a * 2 */
	0x0828d6, /* 04146b * 2 */
	0x0828d8, /* 04146c * 2 */
	0x0828da, /* 04146d * 2 */
	0x0828dc, /* 04146e * 2 */
	0x0828de, /* 04146f * 2 */
	0x0828e0, /* 041470 * 2 */
	0x0828e2, /* 041471 * 2 */
	0x0828e4, /* 041472 * 2 */
	0x0828e6, /* 041473 * 2 */
	0x0828e8, /* 041474 * 2 */
	0x0828ea, /* 041475 * 2 */
	0x0828ec, /* 041476 * 2 */
	0x0828ee, /* 041477 * 2 */
	0x0828f0, /* 041478 * 2 */
	0x0828f2, /* 041479 * 2 */
	0x0828f4, /* 04147a * 2 */
	0x0828f6, /* 04147b * 2 */
	0x0828f8, /* 04147c * 2 */
	0x0828fa, /* 04147d * 2 */
	0x0828fc, /* 04147e * 2 */
	0x0828fe, /* 04147f * 2 */
	0x082900, /* 041480 * 2 */
	0x082902, /* 041481 * 2 */
	0x082904, /* 041482 * 2 */
	0x082906, /* 041483 * 2 */
	0x082908, /* 041484 * 2 */
	0x08290a, /* 041485 * 2 */
	0x08290c, /* 041486 * 2 */
	0x08290e, /* 041487 * 2 */
	0x082910, /* 041488 * 2 */
	0x082912, /* 041489 * 2 */
	0x082914, /* 04148a * 2 */
	0x082916, /* 04148b * 2 */
	0x082918, /* 04148c * 2 */
	0x08291a, /* 04148d * 2 */
	0x08291c, /* 04148e * 2 */
	0x08291e, /* 04148f * 2 */
	0x082920, /* 041490 * 2 */
	0x082922, /* 041491 * 2 */
	0x082924, /* 041492 * 2 */
	0x082926, /* 041493 * 2 */
	0x082928, /* 041494 * 2 */
	0x08292a, /* 041495 * 2 */
	0x08292c, /* 041496 * 2 */
	0x08292e, /* 041497 * 2 */
	0x082930, /* 041498 * 2 */
	0x082932, /* 041499 * 2 */
	0x082934, /* 04149a * 2 */
	0x082936, /* 04149b * 2 */
	0x082938, /* 04149c * 2 */
	0x08293a, /* 04149d * 2 */
	0x08293c, /* 04149e * 2 */
	0x08293e, /* 04149f * 2 */
	0x082940, /* 0414a0 * 2 */
	0x082942, /* 0414a1 * 2 */
	0x082944, /* 0414a2 * 2 */
	0x082946, /* 0414a3 * 2 */
	0x082948, /* 0414a4 * 2 */
	0x08294a, /* 0414a5 * 2 */
	0x08294c, /* 0414a6 * 2 */
	0x08294e, /* 0414a7 * 2 */
	0x082950, /* 0414a8 * 2 */
	0x082952, /* 0414a9 * 2 */
	0x082954, /* 0414aa * 2 */
	0x082956, /* 0414ab * 2 */
	0x082958, /* 0414ac * 2 */
	0x08295a, /* 0414ad * 2 */
	0x08295c, /* 0414ae * 2 */
	0x08295e, /* 0414af * 2 */
	0x082960, /* 0414b0 * 2 */
	0x082962, /* 0414b1 * 2 */
	0x082964, /* 0414b2 * 2 */
	0x082966, /* 0414b3 * 2 */
	0x082968, /* 0414b4 * 2 */
	0x08296a, /* 0414b5 * 2 */
	0x08296c, /* 0414b6 * 2 */
	0x08296e, /* 0414b7 * 2 */
	0x082970, /* 0414b8 * 2 */
	0x082972, /* 0414b9 * 2 */
	0x082974, /* 0414ba * 2 */
	0x082976, /* 0414bb * 2 */
	0x082978, /* 0414bc * 2 */
	0x08297a, /* 0414bd * 2 */
	0x08297c, /* 0414be * 2 */
	0x08297e, /* 0414bf * 2 */
	0x082980, /* 0414c0 * 2 */
	0x082982, /* 0414c1 * 2 */
	0x082984, /* 0414c2 * 2 */
	0x082986, /* 0414c3 * 2 */
	0x082988, /* 0414c4 * 2 */
	0x08298a, /* 0414c5 * 2 */
	0x08298c, /* 0414c6 * 2 */
	0x08298e, /* 0414c7 * 2 */
	0x082990, /* 0414c8 * 2 */
	0x082992, /* 0414c9 * 2 */
	0x082994, /* 0414ca * 2 */
	0x082996, /* 0414cb * 2 */
	0x082998, /* 0414cc * 2 */
	0x08299a, /* 0414cd * 2 */
	0x08299c, /* 0414ce * 2 */
	0x08299e, /* 0414cf * 2 */
	0x0829a0, /* 0414d0 * 2 */
	0x0829a2, /* 0414d1 * 2 */
	0x0829a4, /* 0414d2 * 2 */
	0x0829a6, /* 0414d3 * 2 */
	0x0829a8, /* 0414d4 * 2 */
	0x0829aa, /* 0414d5 * 2 */
	0x0829ac, /* 0414d6 * 2 */
	0x0829ae, /* 0414d7 * 2 */
	0x0829b0, /* 0414d8 * 2 */
	0x0829b2, /* 0414d9 * 2 */
	0x0829b4, /* 0414da * 2 */
	0x0829b6, /* 0414db * 2 */
	0x0829b8, /* 0414dc * 2 */
	0x0829ba, /* 0414dd * 2 */
	0x0829bc, /* 0414de * 2 */
	0x0829be, /* 0414df * 2 */
	0x0829c0, /* 0414e0 * 2 */
	0x0829c2, /* 0414e1 * 2 */
	0x0829c4, /* 0414e2 * 2 */
	0x0829c6, /* 0414e3 * 2 */
	0x0829c8, /* 0414e4 * 2 */
	0x0829ca, /* 0414e5 * 2 */
	0x0829cc, /* 0414e6 * 2 */
	0x0829ce, /* 0414e7 * 2 */
	0x0829d0, /* 0414e8 * 2 */
	0x0829d2, /* 0414e9 * 2 */
	0x0829d4, /* 0414ea * 2 */
	0x0829d6, /* 0414eb * 2 */
	0x0829d8, /* 0414ec * 2 */
	0x0829da, /* 0414ed * 2 */
	0x0829dc, /* 0414ee * 2 */
	0x0829de, /* 0414ef * 2 */
	0x0829e0, /* 0414f0 * 2 */
	0x0829e2, /* 0414f1 * 2 */
	0x0829e4, /* 0414f2 * 2 */
	0x0829e6, /* 0414f3 * 2 */
	0x0829e8, /* 0414f4 * 2 */
	0x0829ea, /* 0414f5 * 2 */
	0x0829ec, /* 0414f6 * 2 */
	0x0829ee, /* 0414f7 * 2 */
	0x0829f0, /* 0414f8 * 2 */
	0x0829f2, /* 0414f9 * 2 */
	0x0829f4, /* 0414fa * 2 */
	0x0829f6, /* 0414fb * 2 */
	0x0829f8, /* 0414fc * 2 */
	0x0829fa, /* 0414fd * 2 */
	0x0829fc, /* 0414fe * 2 */
	0x0829fe, /* 0414ff * 2 */
	0x082a00, /* 041500 * 2 */
	0x082a02, /* 041501 * 2 */
	0x082a04, /* 041502 * 2 */
	0x082a06, /* 041503 * 2 */
	0x082a08, /* 041504 * 2 */
	0x082a0a, /* 041505 * 2 */
	0x082a0c, /* 041506 * 2 */
	0x082a0e, /* 041507 * 2 */
	0x082a10, /* 041508 * 2 */
	0x082a12, /* 041509 * 2 */
	0x082a14, /* 04150a * 2 */
	0x082a16, /* 04150b * 2 */
	0x082a18, /* 04150c * 2 */
	0x082a1a, /* 04150d * 2 */
	0x082a1c, /* 04150e * 2 */
	0x082a1e, /* 04150f * 2 */
	0x082a20, /* 041510 * 2 */
	0x082a22, /* 041511 * 2 */
	0x082a24, /* 041512 * 2 */
	0x082a26, /* 041513 * 2 */
	0x082a28, /* 041514 * 2 */
	0x082a2a, /* 041515 * 2 */
	0x082a2c, /* 041516 * 2 */
	0x082a2e, /* 041517 * 2 */
	0x082a30, /* 041518 * 2 */
	0x082a32, /* 041519 * 2 */
	0x082a34, /* 04151a * 2 */
	0x082a36, /* 04151b * 2 */
	0x082a38, /* 04151c * 2 */
	0x082a3a, /* 04151d * 2 */
	0x082a3c, /* 04151e * 2 */
	0x082a3e, /* 04151f * 2 */
	0x082a40, /* 041520 * 2 */
	0x082a42, /* 041521 * 2 */
	0x082a44, /* 041522 * 2 */
	0x082a46, /* 041523 * 2 */
	0x082a48, /* 041524 * 2 */
	0x082a4a, /* 041525 * 2 */
	0x082a4c, /* 041526 * 2 */
	0x082a4e, /* 041527 * 2 */
	0x082a50, /* 041528 * 2 */
	0x082a52, /* 041529 * 2 */
	0x082a54, /* 04152a * 2 */
	0x082a56, /* 04152b * 2 */
	0x082a58, /* 04152c * 2 */
	0x082a5a, /* 04152d * 2 */
	0x082a5c, /* 04152e * 2 */
	0x082a5e, /* 04152f * 2 */
	0x082a60, /* 041530 * 2 */
	0x082a62, /* 041531 * 2 */
	0x082a64, /* 041532 * 2 */
	0x082a66, /* 041533 * 2 */
	0x082a68, /* 041534 * 2 */
	0x082a6a, /* 041535 * 2 */
	0x082a6c, /* 041536 * 2 */
	0x082a6e, /* 041537 * 2 */
	0x082a70, /* 041538 * 2 */
	0x082a72, /* 041539 * 2 */
	0x082a74, /* 04153a * 2 */
	0x082a76, /* 04153b * 2 */
	0x082a78, /* 04153c * 2 */
	0x082a7a, /* 04153d * 2 */
	0x082a7c, /* 04153e * 2 */
	0x082a7e, /* 04153f * 2 */
	0x082a80, /* 041540 * 2 */
	0x082a82, /* 041541 * 2 */
	0x082a84, /* 041542 * 2 */
	0x082a86, /* 041543 * 2 */
	0x082a88, /* 041544 * 2 */
	0x082a8a, /* 041545 * 2 */
	0x082a8c, /* 041546 * 2 */
	0x082a8e, /* 041547 * 2 */
	0x082a90, /* 041548 * 2 */
	0x082a92, /* 041549 * 2 */
	0x082a94, /* 04154a * 2 */
	0x082a96, /* 04154b * 2 */
	0x082a98, /* 04154c * 2 */
	0x082a9a, /* 04154d * 2 */
	0x082a9c, /* 04154e * 2 */
	0x082a9e, /* 04154f * 2 */
	0x082aa0, /* 041550 * 2 */
	0x082aa2, /* 041551 * 2 */
	0x082aa4, /* 041552 * 2 */
	0x082aa6, /* 041553 * 2 */
	0x082aa8, /* 041554 * 2 */
	0x082aaa, /* 041555 * 2 */
	0x082aac, /* 041556 * 2 */
	0x082aae, /* 041557 * 2 */
	0x082ab0, /* 041558 * 2 */
	0x082ab2, /* 041559 * 2 */
	0x082ab4, /* 04155a * 2 */
	0x082ab6, /* 04155b * 2 */
	0x082ab8, /* 04155c * 2 */
	0x082aba, /* 04155d * 2 */
	0x082abc, /* 04155e * 2 */
	0x082abe, /* 04155f * 2 */
	0x082ac0, /* 041560 * 2 */
	0x082ac2, /* 041561 * 2 */
	0x082ac4, /* 041562 * 2 */
	0x082ac6, /* 041563 * 2 */
	0x082ac8, /* 041564 * 2 */
	0x082aca, /* 041565 * 2 */
	0x082acc, /* 041566 * 2 */
	0x082ace, /* 041567 * 2 */
	0x082ad0, /* 041568 * 2 */
	0x082ad2, /* 041569 * 2 */
	0x082ad4, /* 04156a * 2 */
	0x082ad6, /* 04156b * 2 */
	0x082ad8, /* 04156c * 2 */
	0x082ada, /* 04156d * 2 */
	0x082adc, /* 04156e * 2 */
	0x082ade, /* 04156f * 2 */
	0x082ae0, /* 041570 * 2 */
	0x082ae2, /* 041571 * 2 */
	0x082ae4, /* 041572 * 2 */
	0x082ae6, /* 041573 * 2 */
	0x082ae8, /* 041574 * 2 */
	0x082aea, /* 041575 * 2 */
	0x082aec, /* 041576 * 2 */
	0x082aee, /* 041577 * 2 */
	0x082af0, /* 041578 * 2 */
	0x082af2, /* 041579 * 2 */
	0x082af4, /* 04157a * 2 */
	0x082af6, /* 04157b * 2 */
	0x082af8, /* 04157c * 2 */
	0x082afa, /* 04157d * 2 */
	0x082afc, /* 04157e * 2 */
	0x082afe, /* 04157f * 2 */
	0x082b00, /* 041580 * 2 */
	0x082b02, /* 041581 * 2 */
	0x082b04, /* 041582 * 2 */
	0x082b06, /* 041583 * 2 */
	0x082b08, /* 041584 * 2 */
	0x082b0a, /* 041585 * 2 */
	0x082b0c, /* 041586 * 2 */
	0x082b0e, /* 041587 * 2 */
	0x082b10, /* 041588 * 2 */
	0x082b12, /* 041589 * 2 */
	0x082b14, /* 04158a * 2 */
	0x082b16, /* 04158b * 2 */
	0x082b18, /* 04158c * 2 */
	0x082b1a, /* 04158d * 2 */
	0x082b1c, /* 04158e * 2 */
	0x082b1e, /* 04158f * 2 */
	0x082b20, /* 041590 * 2 */
	0x082b22, /* 041591 * 2 */
	0x082b24, /* 041592 * 2 */
	0x082b26, /* 041593 * 2 */
	0x082b28, /* 041594 * 2 */
	0x082b2a, /* 041595 * 2 */
	0x082b2c, /* 041596 * 2 */
	0x082b2e, /* 041597 * 2 */
	0x082b30, /* 041598 * 2 */
	0x082b32, /* 041599 * 2 */
	0x082b34, /* 04159a * 2 */
	0x082b36, /* 04159b * 2 */
	0x082b38, /* 04159c * 2 */
	0x082b3a, /* 04159d * 2 */
	0x082b3c, /* 04159e * 2 */
	0x082b3e, /* 04159f * 2 */
	0x082b40, /* 0415a0 * 2 */
	0x082b42, /* 0415a1 * 2 */
	0x082b44, /* 0415a2 * 2 */
	0x082b46, /* 0415a3 * 2 */
	0x082b48, /* 0415a4 * 2 */
	0x082b4a, /* 0415a5 * 2 */
	0x082b4c, /* 0415a6 * 2 */
	0x082b4e, /* 0415a7 * 2 */
	0x082b50, /* 0415a8 * 2 */
	0x082b52, /* 0415a9 * 2 */
	0x082b54, /* 0415aa * 2 */
	0x082b56, /* 0415ab * 2 */
	0x082b58, /* 0415ac * 2 */
	0x082b5a, /* 0415ad * 2 */
	0x082b5c, /* 0415ae * 2 */
	0x082b5e, /* 0415af * 2 */
	0x082b60, /* 0415b0 * 2 */
	0x082b62, /* 0415b1 * 2 */
	0x082b64, /* 0415b2 * 2 */
	0x082b66, /* 0415b3 * 2 */
	0x082b68, /* 0415b4 * 2 */
	0x082b6a, /* 0415b5 * 2 */
	0x082b6c, /* 0415b6 * 2 */
	0x082b6e, /* 0415b7 * 2 */
	0x082b70, /* 0415b8 * 2 */
	0x082b72, /* 0415b9 * 2 */
	0x082b74, /* 0415ba * 2 */
	0x082b76, /* 0415bb * 2 */
	0x082b78, /* 0415bc * 2 */
	0x082b7a, /* 0415bd * 2 */
	0x082b7c, /* 0415be * 2 */
	0x082b7e, /* 0415bf * 2 */
	0x082b80, /* 0415c0 * 2 */
	0x082b82, /* 0415c1 * 2 */
	0x082b84, /* 0415c2 * 2 */
	0x082b86, /* 0415c3 * 2 */
	0x082b88, /* 0415c4 * 2 */
	0x082b8a, /* 0415c5 * 2 */
	0x082b8c, /* 0415c6 * 2 */
	0x082b8e, /* 0415c7 * 2 */
	0x082b90, /* 0415c8 * 2 */
	0x082b92, /* 0415c9 * 2 */
	0x082b94, /* 0415ca * 2 */
	0x082b96, /* 0415cb * 2 */
	0x082b98, /* 0415cc * 2 */
	0x082b9a, /* 0415cd * 2 */
	0x082b9c, /* 0415ce * 2 */
	0x082b9e, /* 0415cf * 2 */
	0x082ba0, /* 0415d0 * 2 */
	0x082ba2, /* 0415d1 * 2 */
	0x082ba4, /* 0415d2 * 2 */
	0x082ba6, /* 0415d3 * 2 */
	0x082ba8, /* 0415d4 * 2 */
	0x082baa, /* 0415d5 * 2 */
	0x082bac, /* 0415d6 * 2 */
	0x082bae, /* 0415d7 * 2 */
	0x082bb0, /* 0415d8 * 2 */
	0x082bb2, /* 0415d9 * 2 */
	0x082bb4, /* 0415da * 2 */
	0x082bb6, /* 0415db * 2 */
	0x082bb8, /* 0415dc * 2 */
	0x082bba, /* 0415dd * 2 */
	0x082bbc, /* 0415de * 2 */
	0x082bbe, /* 0415df * 2 */
	0x082bc0, /* 0415e0 * 2 */
	0x082bc2, /* 0415e1 * 2 */
	0x082bc4, /* 0415e2 * 2 */
	0x082bc6, /* 0415e3 * 2 */
	0x082bc8, /* 0415e4 * 2 */
	0x082bca, /* 0415e5 * 2 */
	0x082bcc, /* 0415e6 * 2 */
	0x082bce, /* 0415e7 * 2 */
	0x082bd0, /* 0415e8 * 2 */
	0x082bd2, /* 0415e9 * 2 */
	0x082bd4, /* 0415ea * 2 */
	0x082bd6, /* 0415eb * 2 */
	0x082bd8, /* 0415ec * 2 */
	0x082bda, /* 0415ed * 2 */
	0x082bdc, /* 0415ee * 2 */
	0x082bde, /* 0415ef * 2 */
	0x082be0, /* 0415f0 * 2 */
	0x082be2, /* 0415f1 * 2 */
	0x082be4, /* 0415f2 * 2 */
	0x082be6, /* 0415f3 * 2 */
	0x082be8, /* 0415f4 * 2 */
	0x082bea, /* 0415f5 * 2 */
	0x082bec, /* 0415f6 * 2 */
	0x082bee, /* 0415f7 * 2 */
	0x082bf0, /* 0415f8 * 2 */
	0x082bf2, /* 0415f9 * 2 */
	0x082bf4, /* 0415fa * 2 */
	0x082bf6, /* 0415fb * 2 */
	0x082bf8, /* 0415fc * 2 */
	0x082bfa, /* 0415fd * 2 */
	0x082bfc, /* 0415fe * 2 */
	0x082bfe, /* 0415ff * 2 */
	0x082c00, /* 041600 * 2 */
	0x082c02, /* 041601 * 2 */
	0x082c04, /* 041602 * 2 */
	0x082c06, /* 041603 * 2 */
	0x082c08, /* 041604 * 2 */
	0x082c0a, /* 041605 * 2 */
	0x082c0c, /* 041606 * 2 */
	0x082c0e, /* 041607 * 2 */
	0x082c10, /* 041608 * 2 */
	0x082c12, /* 041609 * 2 */
	0x082c14, /* 04160a * 2 */
	0x082c16, /* 04160b * 2 */
	0x082c18, /* 04160c * 2 */
	0x082c1a, /* 04160d * 2 */
	0x082c1c, /* 04160e * 2 */
	0x082c1e, /* 04160f * 2 */
	0x082c20, /* 041610 * 2 */
	0x082c22, /* 041611 * 2 */
	0x082c24, /* 041612 * 2 */
	0x082c26, /* 041613 * 2 */
	0x082c28, /* 041614 * 2 */
	0x082c2a, /* 041615 * 2 */
	0x082c2c, /* 041616 * 2 */
	0x082c2e, /* 041617 * 2 */
	0x082c30, /* 041618 * 2 */
	0x082c32, /* 041619 * 2 */
	0x082c34, /* 04161a * 2 */
	0x082c36, /* 04161b * 2 */
	0x082c38, /* 04161c * 2 */
	0x082c3a, /* 04161d * 2 */
	0x082c3c, /* 04161e * 2 */
	0x082c3e, /* 04161f * 2 */
	0x082c40, /* 041620 * 2 */
	0x082c42, /* 041621 * 2 */
	0x082c44, /* 041622 * 2 */
	0x082c46, /* 041623 * 2 */
	0x082c48, /* 041624 * 2 */
	0x082c4a, /* 041625 * 2 */
	0x082c4c, /* 041626 * 2 */
	0x082c4e, /* 041627 * 2 */
	0x082c50, /* 041628 * 2 */
	0x082c52, /* 041629 * 2 */
	0x082c54, /* 04162a * 2 */
	0x082c56, /* 04162b * 2 */
	0x082c58, /* 04162c * 2 */
	0x082c5a, /* 04162d * 2 */
	0x082c5c, /* 04162e * 2 */
	0x082c5e, /* 04162f * 2 */
	0x082c60, /* 041630 * 2 */
	0x082c62, /* 041631 * 2 */
	0x082c64, /* 041632 * 2 */
	0x082c66, /* 041633 * 2 */
	0x082c68, /* 041634 * 2 */
	0x082c6a, /* 041635 * 2 */
	0x082c6c, /* 041636 * 2 */
	0x082c6e, /* 041637 * 2 */
	0x082c70, /* 041638 * 2 */
	0x082c72, /* 041639 * 2 */
	0x082c74, /* 04163a * 2 */
	0x082c76, /* 04163b * 2 */
	0x082c78, /* 04163c * 2 */
	0x082c7a, /* 04163d * 2 */
	0x082c7c, /* 04163e * 2 */
	0x082c7e, /* 04163f * 2 */
	0x082c80, /* 041640 * 2 */
	0x082c82, /* 041641 * 2 */
	0x082c84, /* 041642 * 2 */
	0x082c86, /* 041643 * 2 */
	0x082c88, /* 041644 * 2 */
	0x082c8a, /* 041645 * 2 */
	0x082c8c, /* 041646 * 2 */
	0x082c8e, /* 041647 * 2 */
	0x082c90, /* 041648 * 2 */
	0x082c92, /* 041649 * 2 */
	0x082c94, /* 04164a * 2 */
	0x082c96, /* 04164b * 2 */
	0x082c98, /* 04164c * 2 */
	0x082c9a, /* 04164d * 2 */
	0x082c9c, /* 04164e * 2 */
	0x082c9e, /* 04164f * 2 */
	0x082ca0, /* 041650 * 2 */
	0x082ca2, /* 041651 * 2 */
	0x082ca4, /* 041652 * 2 */
	0x082ca6, /* 041653 * 2 */
	0x082ca8, /* 041654 * 2 */
	0x082caa, /* 041655 * 2 */
	0x082cac, /* 041656 * 2 */
	0x082cae, /* 041657 * 2 */
	0x082cb0, /* 041658 * 2 */
	0x082cb2, /* 041659 * 2 */
	0x082cb4, /* 04165a * 2 */
	0x082cb6, /* 04165b * 2 */
	0x082cb8, /* 04165c * 2 */
	0x082cba, /* 04165d * 2 */
	0x082cbc, /* 04165e * 2 */
	0x082cbe, /* 04165f * 2 */
	DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b0s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b0s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b0s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b1s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b1s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b1s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b0s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b0s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b0s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b1s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b1s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b1s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b2s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b2s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b2s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b3s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b3s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b3s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b4s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b4s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b4s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b5s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b5s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b5s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b6s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b6s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b6s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b7s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b7s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b7s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b8s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b8s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b8s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b9s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b9s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b9s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b10s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b10s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b10s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b11s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b11s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b11s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b12s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b12s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b12s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b13s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b13s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b13s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b14s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b14s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b14s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b15s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b15s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b15s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b16s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b16s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b16s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b17s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b17s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b17s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b18s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b18s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b18s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b19s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b19s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b19s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b20s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b20s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b20s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b21s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b21s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b21s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b22s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b22s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b22s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b23s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b23s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b23s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b24s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b24s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b24s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b25s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b25s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b25s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b26s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b26s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b26s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b27s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b27s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b27s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b28s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b28s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b28s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b29s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b29s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b29s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b30s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b30s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b30s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b31s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b31s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b31s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b32s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b32s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b32s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b33s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b33s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b33s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b34s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b34s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b34s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b35s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b35s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b35s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b36s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b36s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b36s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b37s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b37s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b37s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b38s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b38s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b38s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b39s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b39s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b39s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b40s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b40s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b40s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b41s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b41s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b41s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b42s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b42s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b42s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b43s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b43s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b43s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b44s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b44s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b44s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b45s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b45s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b45s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b46s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b46s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b46s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b47s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b47s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b47s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b48s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b48s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b48s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b49s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b49s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b49s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b50s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b50s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b50s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b51s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b51s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b51s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b52s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b52s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b52s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b53s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b53s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b53s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b54s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b54s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b54s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b55s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b55s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b55s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b56s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b56s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b56s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b57s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b57s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b57s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b58s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b58s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b58s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b59s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b59s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b59s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b60s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b60s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b60s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b61s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b61s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b61s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b62s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b62s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b62s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b63s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b63s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b63s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b64s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b64s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b64s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b65s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b65s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b65s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b66s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b66s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b66s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b67s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b67s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b67s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b68s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b68s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b68s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b69s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b69s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b69s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b70s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b70s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b70s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b71s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b71s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b71s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b72s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b72s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b72s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b73s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b73s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b73s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b74s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b74s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b74s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b75s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b75s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b75s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b76s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b76s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b76s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b77s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b77s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b77s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b78s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b78s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b78s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b79s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b79s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b79s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b80s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b80s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b80s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b81s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b81s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b81s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b82s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b82s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b82s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b83s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b83s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b83s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b84s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b84s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b84s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b85s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b85s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b85s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b86s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b86s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b86s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b87s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b87s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b87s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b88s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b88s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b88s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b89s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b89s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b89s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b90s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b90s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b90s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b91s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b91s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b91s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b92s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b92s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b92s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b93s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b93s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b93s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b94s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b94s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b94s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b95s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b95s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b95s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b96s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b96s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b96s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b97s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b97s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b97s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b98s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b98s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b98s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b99s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b99s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b99s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b100s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b100s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b100s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b101s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b101s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b101s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b102s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b102s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b102s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b103s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b103s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b103s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b104s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b104s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b104s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b105s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b105s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b105s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b106s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b106s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b106s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b107s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b107s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b107s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b108s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b108s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b108s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b109s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b109s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b109s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b110s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b110s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b110s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b111s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b111s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b111s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b112s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b112s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b112s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b113s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b113s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b113s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b114s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b114s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b114s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b115s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b115s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b115s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b116s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b116s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b116s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b117s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b117s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b117s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b118s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b118s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b118s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b119s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b119s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b119s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b120s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b120s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b120s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b121s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b121s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b121s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b122s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b122s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b122s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b123s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b123s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b123s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b124s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b124s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b124s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b125s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b125s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b125s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b126s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b126s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b126s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b127s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b127s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b127s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b128s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b128s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b128s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b129s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b129s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b129s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b130s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b130s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b130s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b131s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b131s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b131s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b132s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b132s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b132s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b133s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b133s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b133s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b134s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b134s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b134s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b135s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b135s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b135s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b136s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b136s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b136s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b137s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b137s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b137s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b138s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b138s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b138s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b139s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b139s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b139s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b140s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b140s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b140s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b141s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b141s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b141s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b142s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b142s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b142s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b143s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b143s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b143s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b144s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b144s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b144s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b145s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b145s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b145s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b146s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b146s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b146s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b147s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b147s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b147s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b148s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b148s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b148s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b149s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b149s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b149s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b150s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b150s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b150s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b151s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b151s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b151s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b152s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b152s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b152s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b153s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b153s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b153s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b154s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b154s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b154s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b155s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b155s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b155s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b156s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b156s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b156s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b157s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b157s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b157s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b158s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b158s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b158s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b159s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b159s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b159s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b160s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b160s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b160s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b161s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b161s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b161s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b162s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b162s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b162s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b163s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b163s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b163s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b164s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b164s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b164s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b165s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b165s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b165s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b166s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b166s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b166s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b167s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b167s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b167s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b168s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b168s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b168s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b169s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b169s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b169s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b170s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b170s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b170s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b171s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b171s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b171s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b172s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b172s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b172s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b173s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b173s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b173s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b174s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b174s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b174s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b175s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b175s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b175s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b176s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b176s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b176s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b177s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b177s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b177s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b178s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b178s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b178s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b179s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b179s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b179s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b180s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b180s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b180s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b181s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b181s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b181s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b182s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b182s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b182s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b183s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b183s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b183s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b184s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b184s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b184s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b185s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b185s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b185s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b186s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b186s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b186s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b187s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b187s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b187s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b188s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b188s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b188s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b189s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b189s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b189s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b190s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b190s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b190s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b191s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b191s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b191s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b192s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b192s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b192s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b193s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b193s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b193s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b194s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b194s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b194s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b195s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b195s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b195s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b196s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b196s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b196s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b197s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b197s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b197s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b198s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b198s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b198s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b199s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b199s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b199s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b200s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b200s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b200s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b201s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b201s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_SequenceReg0b201s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b0s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b0s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b0s2_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b1s0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b1s1_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b1s2_OFFSET,
	DWC_DDRPHYA_APBONLY0_SequencerOverride_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_StartVector0b0_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_StartVector0b4_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_StartVector0b8_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_StartVector0b9_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_StartVector0b10_OFFSET,
	DWC_DDRPHYA_INITENG0_p0_StartVector0b15_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_ACSMNopAddr_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat0_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat1_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat2_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat3_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat4_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat5_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat6_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat7_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat8_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat9_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat10_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat11_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat12_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat13_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat14_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat15_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat16_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat17_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat18_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat19_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat20_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat21_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat22_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat23_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat24_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat25_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat26_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat27_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat28_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat29_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat30_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat31_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat32_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat33_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat34_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat35_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat36_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat37_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat38_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat39_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat40_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat41_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat42_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat43_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat44_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat45_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat46_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat47_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat48_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat49_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat50_OFFSET,
	DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat51_OFFSET,
};

static uint16_t phyinit_pie_value[] = {
	0x0000, /* 082000, 041000 * 2 */
	0x0000, /* 082002, 041001 * 2 */
	0x0000, /* 082004, 041002 * 2 */
	0x0000, /* 082006, 041003 * 2 */
	0x0000, /* 082008, 041004 * 2 */
	0x0000, /* 08200a, 041005 * 2 */
	0x0000, /* 08200c, 041006 * 2 */
	0x0000, /* 08200e, 041007 * 2 */
	0x4028, /* 082710, 041388 * 2 */
	0x0000, /* 082712, 041389 * 2 */
	0x0000, /* 082714, 04138a * 2 */
	0x0000, /* 082716, 04138b * 2 */
	0x0000, /* 082718, 04138c * 2 */
	0x0000, /* 08271a, 04138d * 2 */
	0x0000, /* 08271c, 04138e * 2 */
	0x0000, /* 08271e, 04138f * 2 */
	0x0000, /* 082720, 041390 * 2 */
	0x0000, /* 082722, 041391 * 2 */
	0x0000, /* 082724, 041392 * 2 */
	0x0400, /* 082726, 041393 * 2 */
	0x0000, /* 082728, 041394 * 2 */
	0x0000, /* 08272a, 041395 * 2 */
	0x0000, /* 08272c, 041396 * 2 */
	0x0000, /* 08272e, 041397 * 2 */
	0x0000, /* 082730, 041398 * 2 */
	0x0000, /* 082732, 041399 * 2 */
	0x0000, /* 082734, 04139a * 2 */
	0x0000, /* 082736, 04139b * 2 */
	0x0000, /* 082738, 04139c * 2 */
	0x0000, /* 08273a, 04139d * 2 */
	0x0000, /* 08273c, 04139e * 2 */
	0x0000, /* 08273e, 04139f * 2 */
	0x4858, /* 082740, 0413a0 * 2 */
	0x0000, /* 082742, 0413a1 * 2 */
	0x0000, /* 082744, 0413a2 * 2 */
	0x0000, /* 082746, 0413a3 * 2 */
	0x6088, /* 082748, 0413a4 * 2 */
	0x0000, /* 08274a, 0413a5 * 2 */
	0x0000, /* 08274c, 0413a6 * 2 */
	0x0000, /* 08274e, 0413a7 * 2 */
	0x6038, /* 082750, 0413a8 * 2 */
	0x0000, /* 082752, 0413a9 * 2 */
	0x0000, /* 082754, 0413aa * 2 */
	0x0000, /* 082756, 0413ab * 2 */
	0x4858, /* 082758, 0413ac * 2 */
	0x0000, /* 08275a, 0413ad * 2 */
	0x0000, /* 08275c, 0413ae * 2 */
	0x0000, /* 08275e, 0413af * 2 */
	0x4088, /* 082760, 0413b0 * 2 */
	0x0000, /* 082762, 0413b1 * 2 */
	0x0000, /* 082764, 0413b2 * 2 */
	0x0000, /* 082766, 0413b3 * 2 */
	0x0000, /* 082768, 0413b4 * 2 */
	0x0000, /* 08276a, 0413b5 * 2 */
	0x0000, /* 08276c, 0413b6 * 2 */
	0x0000, /* 08276e, 0413b7 * 2 */
	0x0000, /* 082770, 0413b8 * 2 */
	0x0000, /* 082772, 0413b9 * 2 */
	0x0000, /* 082774, 0413ba * 2 */
	0x2b00, /* 082776, 0413bb * 2 */
	0x0000, /* 082778, 0413bc * 2 */
	0x0000, /* 08277a, 0413bd * 2 */
	0x0000, /* 08277c, 0413be * 2 */
	0x0800, /* 08277e, 0413bf * 2 */
	0x4068, /* 082780, 0413c0 * 2 */
	0x0000, /* 082782, 0413c1 * 2 */
	0x0000, /* 082784, 0413c2 * 2 */
	0x0000, /* 082786, 0413c3 * 2 */
	0x0000, /* 082788, 0413c4 * 2 */
	0x0000, /* 08278a, 0413c5 * 2 */
	0x0000, /* 08278c, 0413c6 * 2 */
	0x0000, /* 08278e, 0413c7 * 2 */
	0x4028, /* 082790, 0413c8 * 2 */
	0x0000, /* 082792, 0413c9 * 2 */
	0x0000, /* 082794, 0413ca * 2 */
	0x0000, /* 082796, 0413cb * 2 */
	0x0000, /* 082798, 0413cc * 2 */
	0x0000, /* 08279a, 0413cd * 2 */
	0x0000, /* 08279c, 0413ce * 2 */
	0x0000, /* 08279e, 0413cf * 2 */
	0x0000, /* 0827a0, 0413d0 * 2 */
	0x0000, /* 0827a2, 0413d1 * 2 */
	0x0000, /* 0827a4, 0413d2 * 2 */
	0x0400, /* 0827a6, 0413d3 * 2 */
	0x0000, /* 0827a8, 0413d4 * 2 */
	0x0000, /* 0827aa, 0413d5 * 2 */
	0x0000, /* 0827ac, 0413d6 * 2 */
	0x0000, /* 0827ae, 0413d7 * 2 */
	0x0000, /* 0827b0, 0413d8 * 2 */
	0x0000, /* 0827b2, 0413d9 * 2 */
	0x0000, /* 0827b4, 0413da * 2 */
	0x0000, /* 0827b6, 0413db * 2 */
	0x0000, /* 0827b8, 0413dc * 2 */
	0x0000, /* 0827ba, 0413dd * 2 */
	0x0000, /* 0827bc, 0413de * 2 */
	0x0000, /* 0827be, 0413df * 2 */
	0x4858, /* 0827c0, 0413e0 * 2 */
	0x0000, /* 0827c2, 0413e1 * 2 */
	0x0000, /* 0827c4, 0413e2 * 2 */
	0x0000, /* 0827c6, 0413e3 * 2 */
	0x6208, /* 0827c8, 0413e4 * 2 */
	0x0000, /* 0827ca, 0413e5 * 2 */
	0x0000, /* 0827cc, 0413e6 * 2 */
	0x0000, /* 0827ce, 0413e7 * 2 */
	0x6038, /* 0827d0, 0413e8 * 2 */
	0x0000, /* 0827d2, 0413e9 * 2 */
	0x0000, /* 0827d4, 0413ea * 2 */
	0x0000, /* 0827d6, 0413eb * 2 */
	0x4858, /* 0827d8, 0413ec * 2 */
	0x0000, /* 0827da, 0413ed * 2 */
	0x0000, /* 0827dc, 0413ee * 2 */
	0x0000, /* 0827de, 0413ef * 2 */
	0x4208, /* 0827e0, 0413f0 * 2 */
	0x0000, /* 0827e2, 0413f1 * 2 */
	0x0000, /* 0827e4, 0413f2 * 2 */
	0x0000, /* 0827e6, 0413f3 * 2 */
	0x0000, /* 0827e8, 0413f4 * 2 */
	0x0000, /* 0827ea, 0413f5 * 2 */
	0x0000, /* 0827ec, 0413f6 * 2 */
	0x0000, /* 0827ee, 0413f7 * 2 */
	0x0000, /* 0827f0, 0413f8 * 2 */
	0x0000, /* 0827f2, 0413f9 * 2 */
	0x0000, /* 0827f4, 0413fa * 2 */
	0x2b00, /* 0827f6, 0413fb * 2 */
	0x0000, /* 0827f8, 0413fc * 2 */
	0x0000, /* 0827fa, 0413fd * 2 */
	0x0000, /* 0827fc, 0413fe * 2 */
	0x0800, /* 0827fe, 0413ff * 2 */
	0x4068, /* 082800, 041400 * 2 */
	0x0000, /* 082802, 041401 * 2 */
	0x0000, /* 082804, 041402 * 2 */
	0x0000, /* 082806, 041403 * 2 */
	0x0000, /* 082808, 041404 * 2 */
	0x0000, /* 08280a, 041405 * 2 */
	0x0000, /* 08280c, 041406 * 2 */
	0x0000, /* 08280e, 041407 * 2 */
	0x4e58, /* 082810, 041408 * 2 */
	0x0000, /* 082812, 041409 * 2 */
	0x0000, /* 082814, 04140a * 2 */
	0x0000, /* 082816, 04140b * 2 */
	0x4208, /* 082818, 04140c * 2 */
	0x0000, /* 08281a, 04140d * 2 */
	0x0000, /* 08281c, 04140e * 2 */
	0x0000, /* 08281e, 04140f * 2 */
	0x0000, /* 082820, 041410 * 2 */
	0x0000, /* 082822, 041411 * 2 */
	0x0000, /* 082824, 041412 * 2 */
	0x0000, /* 082826, 041413 * 2 */
	0x0000, /* 082828, 041414 * 2 */
	0x0000, /* 08282a, 041415 * 2 */
	0x0000, /* 08282c, 041416 * 2 */
	0x0000, /* 08282e, 041417 * 2 */
	0x4370, /* 082830, 041418 * 2 */
	0x0000, /* 082832, 041419 * 2 */
	0x0000, /* 082834, 04141a * 2 */
	0x0000, /* 082836, 04141b * 2 */
	0x0000, /* 082838, 04141c * 2 */
	0x0000, /* 08283a, 04141d * 2 */
	0x0000, /* 08283c, 04141e * 2 */
	0x0000, /* 08283e, 04141f * 2 */
	0x4040, /* 082840, 041420 * 2 */
	0x0000, /* 082842, 041421 * 2 */
	0x0000, /* 082844, 041422 * 2 */
	0x0000, /* 082846, 041423 * 2 */
	0x0000, /* 082848, 041424 * 2 */
	0x0000, /* 08284a, 041425 * 2 */
	0x0000, /* 08284c, 041426 * 2 */
	0x0000, /* 08284e, 041427 * 2 */
	0x52d8, /* 082850, 041428 * 2 */
	0x0000, /* 082852, 041429 * 2 */
	0x0000, /* 082854, 04142a * 2 */
	0x0000, /* 082856, 04142b * 2 */
	0x6008, /* 082858, 04142c * 2 */
	0x0000, /* 08285a, 04142d * 2 */
	0x0000, /* 08285c, 04142e * 2 */
	0x0000, /* 08285e, 04142f * 2 */
	0x0000, /* 082860, 041430 * 2 */
	0x0000, /* 082862, 041431 * 2 */
	0x0000, /* 082864, 041432 * 2 */
	0x5b00, /* 082866, 041433 * 2 */
	0x0000, /* 082868, 041434 * 2 */
	0x0000, /* 08286a, 041435 * 2 */
	0x0000, /* 08286c, 041436 * 2 */
	0x0000, /* 08286e, 041437 * 2 */
	0x40f0, /* 082870, 041438 * 2 */
	0x0000, /* 082872, 041439 * 2 */
	0x0000, /* 082874, 04143a * 2 */
	0x0000, /* 082876, 04143b * 2 */
	0x0000, /* 082878, 04143c * 2 */
	0x0000, /* 08287a, 04143d * 2 */
	0x0000, /* 08287c, 04143e * 2 */
	0x0000, /* 08287e, 04143f * 2 */
	0x4fd8, /* 082880, 041440 * 2 */
	0x0000, /* 082882, 041441 * 2 */
	0x0000, /* 082884, 041442 * 2 */
	0x0000, /* 082886, 041443 * 2 */
	0x4008, /* 082888, 041444 * 2 */
	0x0000, /* 08288a, 041445 * 2 */
	0x0000, /* 08288c, 041446 * 2 */
	0x0000, /* 08288e, 041447 * 2 */
	0x0000, /* 082890, 041448 * 2 */
	0x0000, /* 082892, 041449 * 2 */
	0x0000, /* 082894, 04144a * 2 */
	0x2b00, /* 082896, 04144b * 2 */
	0x0000, /* 082898, 04144c * 2 */
	0x0000, /* 08289a, 04144d * 2 */
	0x0000, /* 08289c, 04144e * 2 */
	0x0000, /* 08289e, 04144f * 2 */
	0x5058, /* 0828a0, 041450 * 2 */
	0x0000, /* 0828a2, 041451 * 2 */
	0x0000, /* 0828a4, 041452 * 2 */
	0x0000, /* 0828a6, 041453 * 2 */
	0x4008, /* 0828a8, 041454 * 2 */
	0x0000, /* 0828aa, 041455 * 2 */
	0x0000, /* 0828ac, 041456 * 2 */
	0x0000, /* 0828ae, 041457 * 2 */
	0x0000, /* 0828b0, 041458 * 2 */
	0x0000, /* 0828b2, 041459 * 2 */
	0x0000, /* 0828b4, 04145a * 2 */
	0x2b00, /* 0828b6, 04145b * 2 */
	0x0000, /* 0828b8, 04145c * 2 */
	0x0000, /* 0828ba, 04145d * 2 */
	0x0000, /* 0828bc, 04145e * 2 */
	0x0000, /* 0828be, 04145f * 2 */
	0x50d8, /* 0828c0, 041460 * 2 */
	0x0000, /* 0828c2, 041461 * 2 */
	0x0000, /* 0828c4, 041462 * 2 */
	0x0000, /* 0828c6, 041463 * 2 */
	0x4088, /* 0828c8, 041464 * 2 */
	0x0000, /* 0828ca, 041465 * 2 */
	0x0000, /* 0828cc, 041466 * 2 */
	0x0000, /* 0828ce, 041467 * 2 */
	0x0000, /* 0828d0, 041468 * 2 */
	0x0000, /* 0828d2, 041469 * 2 */
	0x0000, /* 0828d4, 04146a * 2 */
	0x2b00, /* 0828d6, 04146b * 2 */
	0x0000, /* 0828d8, 04146c * 2 */
	0x0000, /* 0828da, 04146d * 2 */
	0x0000, /* 0828dc, 04146e * 2 */
	0x0000, /* 0828de, 04146f * 2 */
	0x5158, /* 0828e0, 041470 * 2 */
	0x0000, /* 0828e2, 041471 * 2 */
	0x0000, /* 0828e4, 041472 * 2 */
	0x0000, /* 0828e6, 041473 * 2 */
	0x4008, /* 0828e8, 041474 * 2 */
	0x0000, /* 0828ea, 041475 * 2 */
	0x0000, /* 0828ec, 041476 * 2 */
	0x0000, /* 0828ee, 041477 * 2 */
	0x0000, /* 0828f0, 041478 * 2 */
	0x0000, /* 0828f2, 041479 * 2 */
	0x0000, /* 0828f4, 04147a * 2 */
	0x5b00, /* 0828f6, 04147b * 2 */
	0x0000, /* 0828f8, 04147c * 2 */
	0x0000, /* 0828fa, 04147d * 2 */
	0x0000, /* 0828fc, 04147e * 2 */
	0x0000, /* 0828fe, 04147f * 2 */
	0x402c, /* 082900, 041480 * 2 */
	0x0d00, /* 082902, 041481 * 2 */
	0x0001, /* 082904, 041482 * 2 */
	0x0400, /* 082906, 041483 * 2 */
	0x4050, /* 082908, 041484 * 2 */
	0x0800, /* 08290a, 041485 * 2 */
	0x0000, /* 08290c, 041486 * 2 */
	0x0000, /* 08290e, 041487 * 2 */
	0x0000, /* 082910, 041488 * 2 */
	0x0000, /* 082912, 041489 * 2 */
	0x0000, /* 082914, 04148a * 2 */
	0x0400, /* 082916, 04148b * 2 */
	0x0000, /* 082918, 04148c * 2 */
	0x0000, /* 08291a, 04148d * 2 */
	0x0000, /* 08291c, 04148e * 2 */
	0x0000, /* 08291e, 04148f * 2 */
	0x0000, /* 082920, 041490 * 2 */
	0x0000, /* 082922, 041491 * 2 */
	0x0000, /* 082924, 041492 * 2 */
	0x0400, /* 082926, 041493 * 2 */
	0x4050, /* 082928, 041494 * 2 */
	0x0803, /* 08292a, 041495 * 2 */
	0x0000, /* 08292c, 041496 * 2 */
	0x0000, /* 08292e, 041497 * 2 */
	0x0000, /* 082930, 041498 * 2 */
	0x0000, /* 082932, 041499 * 2 */
	0x0000, /* 082934, 04149a * 2 */
	0x7f00, /* 082936, 04149b * 2 */
	0x0000, /* 082938, 04149c * 2 */
	0x0000, /* 08293a, 04149d * 2 */
	0x0000, /* 08293c, 04149e * 2 */
	0x0400, /* 08293e, 04149f * 2 */
	0x407c, /* 082940, 0414a0 * 2 */
	0x0000, /* 082942, 0414a1 * 2 */
	0x0000, /* 082944, 0414a2 * 2 */
	0x0400, /* 082946, 0414a3 * 2 */
	0x0000, /* 082948, 0414a4 * 2 */
	0x0000, /* 08294a, 0414a5 * 2 */
	0x0000, /* 08294c, 0414a6 * 2 */
	0x0000, /* 08294e, 0414a7 * 2 */
	0x0000, /* 082950, 0414a8 * 2 */
	0x0000, /* 082952, 0414a9 * 2 */
	0x0000, /* 082954, 0414aa * 2 */
	0x0400, /* 082956, 0414ab * 2 */
	0x0000, /* 082958, 0414ac * 2 */
	0x0000, /* 08295a, 0414ad * 2 */
	0x0001, /* 08295c, 0414ae * 2 */
	0x0000, /* 08295e, 0414af * 2 */
	0x0000, /* 082960, 0414b0 * 2 */
	0x0000, /* 082962, 0414b1 * 2 */
	0x0000, /* 082964, 0414b2 * 2 */
	0x0400, /* 082966, 0414b3 * 2 */
	0x0000, /* 082968, 0414b4 * 2 */
	0x0000, /* 08296a, 0414b5 * 2 */
	0x0000, /* 08296c, 0414b6 * 2 */
	0x0000, /* 08296e, 0414b7 * 2 */
	0x0000, /* 082970, 0414b8 * 2 */
	0x0000, /* 082972, 0414b9 * 2 */
	0x0000, /* 082974, 0414ba * 2 */
	0x0000, /* 082976, 0414bb * 2 */
	0x0000, /* 082978, 0414bc * 2 */
	0x0000, /* 08297a, 0414bd * 2 */
	0x0000, /* 08297c, 0414be * 2 */
	0x0000, /* 08297e, 0414bf * 2 */
	0x402c, /* 082980, 0414c0 * 2 */
	0x0d00, /* 082982, 0414c1 * 2 */
	0x0001, /* 082984, 0414c2 * 2 */
	0x0000, /* 082986, 0414c3 * 2 */
	0x4050, /* 082988, 0414c4 * 2 */
	0x0800, /* 08298a, 0414c5 * 2 */
	0x0000, /* 08298c, 0414c6 * 2 */
	0x0000, /* 08298e, 0414c7 * 2 */
	0x0000, /* 082990, 0414c8 * 2 */
	0x0000, /* 082992, 0414c9 * 2 */
	0x0000, /* 082994, 0414ca * 2 */
	0x0000, /* 082996, 0414cb * 2 */
	0x0000, /* 082998, 0414cc * 2 */
	0x0000, /* 08299a, 0414cd * 2 */
	0x0000, /* 08299c, 0414ce * 2 */
	0x0000, /* 08299e, 0414cf * 2 */
	0x0000, /* 0829a0, 0414d0 * 2 */
	0x0000, /* 0829a2, 0414d1 * 2 */
	0x0000, /* 0829a4, 0414d2 * 2 */
	0x0000, /* 0829a6, 0414d3 * 2 */
	0x4050, /* 0829a8, 0414d4 * 2 */
	0x0803, /* 0829aa, 0414d5 * 2 */
	0x0000, /* 0829ac, 0414d6 * 2 */
	0x0000, /* 0829ae, 0414d7 * 2 */
	0x0000, /* 0829b0, 0414d8 * 2 */
	0x0000, /* 0829b2, 0414d9 * 2 */
	0x0000, /* 0829b4, 0414da * 2 */
	0x0000, /* 0829b6, 0414db * 2 */
	0x0000, /* 0829b8, 0414dc * 2 */
	0x0000, /* 0829ba, 0414dd * 2 */
	0x0000, /* 0829bc, 0414de * 2 */
	0x0000, /* 0829be, 0414df * 2 */
	0x0000, /* 0829c0, 0414e0 * 2 */
	0x0000, /* 0829c2, 0414e1 * 2 */
	0x0000, /* 0829c4, 0414e2 * 2 */
	0x0000, /* 0829c6, 0414e3 * 2 */
	0x4050, /* 0829c8, 0414e4 * 2 */
	0x0800, /* 0829ca, 0414e5 * 2 */
	0x0000, /* 0829cc, 0414e6 * 2 */
	0x0000, /* 0829ce, 0414e7 * 2 */
	0x0000, /* 0829d0, 0414e8 * 2 */
	0x0000, /* 0829d2, 0414e9 * 2 */
	0x0000, /* 0829d4, 0414ea * 2 */
	0x6b00, /* 0829d6, 0414eb * 2 */
	0x0000, /* 0829d8, 0414ec * 2 */
	0x0000, /* 0829da, 0414ed * 2 */
	0x0000, /* 0829dc, 0414ee * 2 */
	0x0400, /* 0829de, 0414ef * 2 */
	0x0000, /* 0829e0, 0414f0 * 2 */
	0x0000, /* 0829e2, 0414f1 * 2 */
	0x0000, /* 0829e4, 0414f2 * 2 */
	0x0000, /* 0829e6, 0414f3 * 2 */
	0x407c, /* 0829e8, 0414f4 * 2 */
	0x0000, /* 0829ea, 0414f5 * 2 */
	0x0000, /* 0829ec, 0414f6 * 2 */
	0x0000, /* 0829ee, 0414f7 * 2 */
	0x0000, /* 0829f0, 0414f8 * 2 */
	0x0000, /* 0829f2, 0414f9 * 2 */
	0x0000, /* 0829f4, 0414fa * 2 */
	0x0000, /* 0829f6, 0414fb * 2 */
	0x0000, /* 0829f8, 0414fc * 2 */
	0x0000, /* 0829fa, 0414fd * 2 */
	0x0000, /* 0829fc, 0414fe * 2 */
	0x0000, /* 0829fe, 0414ff * 2 */
	0x0000, /* 082a00, 041500 * 2 */
	0x0000, /* 082a02, 041501 * 2 */
	0x0001, /* 082a04, 041502 * 2 */
	0x0000, /* 082a06, 041503 * 2 */
	0x0000, /* 082a08, 041504 * 2 */
	0x0000, /* 082a0a, 041505 * 2 */
	0x0000, /* 082a0c, 041506 * 2 */
	0x0000, /* 082a0e, 041507 * 2 */
	0x0000, /* 082a10, 041508 * 2 */
	0x0000, /* 082a12, 041509 * 2 */
	0x0000, /* 082a14, 04150a * 2 */
	0x6b00, /* 082a16, 04150b * 2 */
	0x0000, /* 082a18, 04150c * 2 */
	0x0000, /* 082a1a, 04150d * 2 */
	0x0000, /* 082a1c, 04150e * 2 */
	0x2000, /* 082a1e, 04150f * 2 */
	0x0000, /* 082a20, 041510 * 2 */
	0x0000, /* 082a22, 041511 * 2 */
	0x0000, /* 082a24, 041512 * 2 */
	0x0000, /* 082a26, 041513 * 2 */
	0x0000, /* 082a28, 041514 * 2 */
	0x0000, /* 082a2a, 041515 * 2 */
	0x0000, /* 082a2c, 041516 * 2 */
	0x0000, /* 082a2e, 041517 * 2 */
	0x402c, /* 082a30, 041518 * 2 */
	0x0d00, /* 082a32, 041519 * 2 */
	0x0001, /* 082a34, 04151a * 2 */
	0x0000, /* 082a36, 04151b * 2 */
	0x5198, /* 082a38, 04151c * 2 */
	0x0803, /* 082a3a, 04151d * 2 */
	0x0000, /* 082a3c, 04151e * 2 */
	0x0000, /* 082a3e, 04151f * 2 */
	0x0000, /* 082a40, 041520 * 2 */
	0x0000, /* 082a42, 041521 * 2 */
	0x0000, /* 082a44, 041522 * 2 */
	0x3b00, /* 082a46, 041523 * 2 */
	0x0000, /* 082a48, 041524 * 2 */
	0x0000, /* 082a4a, 041525 * 2 */
	0x0000, /* 082a4c, 041526 * 2 */
	0x0000, /* 082a4e, 041527 * 2 */
	0x5218, /* 082a50, 041528 * 2 */
	0x0803, /* 082a52, 041529 * 2 */
	0x0000, /* 082a54, 04152a * 2 */
	0x0000, /* 082a56, 04152b * 2 */
	0x0000, /* 082a58, 04152c * 2 */
	0x0000, /* 082a5a, 04152d * 2 */
	0x0000, /* 082a5c, 04152e * 2 */
	0x0000, /* 082a5e, 04152f * 2 */
	0x0000, /* 082a60, 041530 * 2 */
	0x0000, /* 082a62, 041531 * 2 */
	0x0000, /* 082a64, 041532 * 2 */
	0x6b00, /* 082a66, 041533 * 2 */
	0x0000, /* 082a68, 041534 * 2 */
	0x0000, /* 082a6a, 041535 * 2 */
	0x0000, /* 082a6c, 041536 * 2 */
	0x0400, /* 082a6e, 041537 * 2 */
	0x407c, /* 082a70, 041538 * 2 */
	0x0000, /* 082a72, 041539 * 2 */
	0x0000, /* 082a74, 04153a * 2 */
	0x0000, /* 082a76, 04153b * 2 */
	0x0000, /* 082a78, 04153c * 2 */
	0x0000, /* 082a7a, 04153d * 2 */
	0x0000, /* 082a7c, 04153e * 2 */
	0x0000, /* 082a7e, 04153f * 2 */
	0x0000, /* 082a80, 041540 * 2 */
	0x0000, /* 082a82, 041541 * 2 */
	0x0000, /* 082a84, 041542 * 2 */
	0x0000, /* 082a86, 041543 * 2 */
	0x0000, /* 082a88, 041544 * 2 */
	0x0000, /* 082a8a, 041545 * 2 */
	0x0001, /* 082a8c, 041546 * 2 */
	0x0000, /* 082a8e, 041547 * 2 */
	0x0000, /* 082a90, 041548 * 2 */
	0x0000, /* 082a92, 041549 * 2 */
	0x0000, /* 082a94, 04154a * 2 */
	0x1b00, /* 082a96, 04154b * 2 */
	0x0000, /* 082a98, 04154c * 2 */
	0x0000, /* 082a9a, 04154d * 2 */
	0x0000, /* 082a9c, 04154e * 2 */
	0x0400, /* 082a9e, 04154f * 2 */
	0x52d8, /* 082aa0, 041550 * 2 */
	0x0000, /* 082aa2, 041551 * 2 */
	0x0000, /* 082aa4, 041552 * 2 */
	0x0000, /* 082aa6, 041553 * 2 */
	0x6008, /* 082aa8, 041554 * 2 */
	0x0000, /* 082aaa, 041555 * 2 */
	0x0000, /* 082aac, 041556 * 2 */
	0x0000, /* 082aae, 041557 * 2 */
	0x0000, /* 082ab0, 041558 * 2 */
	0x0000, /* 082ab2, 041559 * 2 */
	0x0000, /* 082ab4, 04155a * 2 */
	0x5b00, /* 082ab6, 04155b * 2 */
	0x0000, /* 082ab8, 04155c * 2 */
	0x0000, /* 082aba, 04155d * 2 */
	0x0000, /* 082abc, 04155e * 2 */
	0x0000, /* 082abe, 04155f * 2 */
	0x40f0, /* 082ac0, 041560 * 2 */
	0x0000, /* 082ac2, 041561 * 2 */
	0x0000, /* 082ac4, 041562 * 2 */
	0x0000, /* 082ac6, 041563 * 2 */
	0x0000, /* 082ac8, 041564 * 2 */
	0x0000, /* 082aca, 041565 * 2 */
	0x0000, /* 082acc, 041566 * 2 */
	0x0000, /* 082ace, 041567 * 2 */
	0x4fd8, /* 082ad0, 041568 * 2 */
	0x0000, /* 082ad2, 041569 * 2 */
	0x0000, /* 082ad4, 04156a * 2 */
	0x0000, /* 082ad6, 04156b * 2 */
	0x4008, /* 082ad8, 04156c * 2 */
	0x0000, /* 082ada, 04156d * 2 */
	0x0000, /* 082adc, 04156e * 2 */
	0x0000, /* 082ade, 04156f * 2 */
	0x0000, /* 082ae0, 041570 * 2 */
	0x0000, /* 082ae2, 041571 * 2 */
	0x0000, /* 082ae4, 041572 * 2 */
	0x2b00, /* 082ae6, 041573 * 2 */
	0x0000, /* 082ae8, 041574 * 2 */
	0x0000, /* 082aea, 041575 * 2 */
	0x0000, /* 082aec, 041576 * 2 */
	0x0000, /* 082aee, 041577 * 2 */
	0x5058, /* 082af0, 041578 * 2 */
	0x0000, /* 082af2, 041579 * 2 */
	0x0000, /* 082af4, 04157a * 2 */
	0x0000, /* 082af6, 04157b * 2 */
	0x4008, /* 082af8, 04157c * 2 */
	0x0000, /* 082afa, 04157d * 2 */
	0x0000, /* 082afc, 04157e * 2 */
	0x0000, /* 082afe, 04157f * 2 */
	0x0000, /* 082b00, 041580 * 2 */
	0x0000, /* 082b02, 041581 * 2 */
	0x0000, /* 082b04, 041582 * 2 */
	0x2b00, /* 082b06, 041583 * 2 */
	0x0000, /* 082b08, 041584 * 2 */
	0x0000, /* 082b0a, 041585 * 2 */
	0x0000, /* 082b0c, 041586 * 2 */
	0x0000, /* 082b0e, 041587 * 2 */
	0x50d8, /* 082b10, 041588 * 2 */
	0x0000, /* 082b12, 041589 * 2 */
	0x0000, /* 082b14, 04158a * 2 */
	0x0000, /* 082b16, 04158b * 2 */
	0x4088, /* 082b18, 04158c * 2 */
	0x0000, /* 082b1a, 04158d * 2 */
	0x0000, /* 082b1c, 04158e * 2 */
	0x0000, /* 082b1e, 04158f * 2 */
	0x0000, /* 082b20, 041590 * 2 */
	0x0000, /* 082b22, 041591 * 2 */
	0x0000, /* 082b24, 041592 * 2 */
	0x2b00, /* 082b26, 041593 * 2 */
	0x0000, /* 082b28, 041594 * 2 */
	0x0000, /* 082b2a, 041595 * 2 */
	0x0000, /* 082b2c, 041596 * 2 */
	0x0000, /* 082b2e, 041597 * 2 */
	0x5158, /* 082b30, 041598 * 2 */
	0x0000, /* 082b32, 041599 * 2 */
	0x0000, /* 082b34, 04159a * 2 */
	0x0000, /* 082b36, 04159b * 2 */
	0x4008, /* 082b38, 04159c * 2 */
	0x0000, /* 082b3a, 04159d * 2 */
	0x0000, /* 082b3c, 04159e * 2 */
	0x0000, /* 082b3e, 04159f * 2 */
	0x0000, /* 082b40, 0415a0 * 2 */
	0x0000, /* 082b42, 0415a1 * 2 */
	0x0000, /* 082b44, 0415a2 * 2 */
	0x5b00, /* 082b46, 0415a3 * 2 */
	0x0000, /* 082b48, 0415a4 * 2 */
	0x0000, /* 082b4a, 0415a5 * 2 */
	0x0000, /* 082b4c, 0415a6 * 2 */
	0x0000, /* 082b4e, 0415a7 * 2 */
	0x402c, /* 082b50, 0415a8 * 2 */
	0x0d00, /* 082b52, 0415a9 * 2 */
	0x0001, /* 082b54, 0415aa * 2 */
	0x0400, /* 082b56, 0415ab * 2 */
	0x4050, /* 082b58, 0415ac * 2 */
	0x0800, /* 082b5a, 0415ad * 2 */
	0x0000, /* 082b5c, 0415ae * 2 */
	0x0000, /* 082b5e, 0415af * 2 */
	0x0000, /* 082b60, 0415b0 * 2 */
	0x0000, /* 082b62, 0415b1 * 2 */
	0x0000, /* 082b64, 0415b2 * 2 */
	0x0400, /* 082b66, 0415b3 * 2 */
	0x4050, /* 082b68, 0415b4 * 2 */
	0x0803, /* 082b6a, 0415b5 * 2 */
	0x0000, /* 082b6c, 0415b6 * 2 */
	0x0000, /* 082b6e, 0415b7 * 2 */
	0x0000, /* 082b70, 0415b8 * 2 */
	0x0000, /* 082b72, 0415b9 * 2 */
	0x0000, /* 082b74, 0415ba * 2 */
	0x6f00, /* 082b76, 0415bb * 2 */
	0x0000, /* 082b78, 0415bc * 2 */
	0x0000, /* 082b7a, 0415bd * 2 */
	0x0000, /* 082b7c, 0415be * 2 */
	0x0400, /* 082b7e, 0415bf * 2 */
	0x407c, /* 082b80, 0415c0 * 2 */
	0x0000, /* 082b82, 0415c1 * 2 */
	0x0000, /* 082b84, 0415c2 * 2 */
	0x0400, /* 082b86, 0415c3 * 2 */
	0x0000, /* 082b88, 0415c4 * 2 */
	0x0000, /* 082b8a, 0415c5 * 2 */
	0x0000, /* 082b8c, 0415c6 * 2 */
	0x0000, /* 082b8e, 0415c7 * 2 */
	0x0000, /* 082b90, 0415c8 * 2 */
	0x0000, /* 082b92, 0415c9 * 2 */
	0x0000, /* 082b94, 0415ca * 2 */
	0x0400, /* 082b96, 0415cb * 2 */
	0x0000, /* 082b98, 0415cc * 2 */
	0x0000, /* 082b9a, 0415cd * 2 */
	0x0001, /* 082b9c, 0415ce * 2 */
	0x0000, /* 082b9e, 0415cf * 2 */
	0x0000, /* 082ba0, 0415d0 * 2 */
	0x0000, /* 082ba2, 0415d1 * 2 */
	0x0000, /* 082ba4, 0415d2 * 2 */
	0x0400, /* 082ba6, 0415d3 * 2 */
	0x0000, /* 082ba8, 0415d4 * 2 */
	0x0000, /* 082baa, 0415d5 * 2 */
	0x0000, /* 082bac, 0415d6 * 2 */
	0x0000, /* 082bae, 0415d7 * 2 */
	0x0000, /* 082bb0, 0415d8 * 2 */
	0x0000, /* 082bb2, 0415d9 * 2 */
	0x0000, /* 082bb4, 0415da * 2 */
	0x0000, /* 082bb6, 0415db * 2 */
	0x0000, /* 082bb8, 0415dc * 2 */
	0x0000, /* 082bba, 0415dd * 2 */
	0x0000, /* 082bbc, 0415de * 2 */
	0x0000, /* 082bbe, 0415df * 2 */
	0x402c, /* 082bc0, 0415e0 * 2 */
	0x0d00, /* 082bc2, 0415e1 * 2 */
	0x0001, /* 082bc4, 0415e2 * 2 */
	0x0000, /* 082bc6, 0415e3 * 2 */
	0x4050, /* 082bc8, 0415e4 * 2 */
	0x0800, /* 082bca, 0415e5 * 2 */
	0x0000, /* 082bcc, 0415e6 * 2 */
	0x0000, /* 082bce, 0415e7 * 2 */
	0x0000, /* 082bd0, 0415e8 * 2 */
	0x0000, /* 082bd2, 0415e9 * 2 */
	0x0000, /* 082bd4, 0415ea * 2 */
	0x0000, /* 082bd6, 0415eb * 2 */
	0x4050, /* 082bd8, 0415ec * 2 */
	0x0803, /* 082bda, 0415ed * 2 */
	0x0000, /* 082bdc, 0415ee * 2 */
	0x0000, /* 082bde, 0415ef * 2 */
	0x0000, /* 082be0, 0415f0 * 2 */
	0x0000, /* 082be2, 0415f1 * 2 */
	0x0000, /* 082be4, 0415f2 * 2 */
	0x0000, /* 082be6, 0415f3 * 2 */
	0x4050, /* 082be8, 0415f4 * 2 */
	0x0800, /* 082bea, 0415f5 * 2 */
	0x0000, /* 082bec, 0415f6 * 2 */
	0x0000, /* 082bee, 0415f7 * 2 */
	0x0000, /* 082bf0, 0415f8 * 2 */
	0x0000, /* 082bf2, 0415f9 * 2 */
	0x0000, /* 082bf4, 0415fa * 2 */
	0x4b00, /* 082bf6, 0415fb * 2 */
	0x0000, /* 082bf8, 0415fc * 2 */
	0x0000, /* 082bfa, 0415fd * 2 */
	0x0000, /* 082bfc, 0415fe * 2 */
	0x0400, /* 082bfe, 0415ff * 2 */
	0x0000, /* 082c00, 041600 * 2 */
	0x0000, /* 082c02, 041601 * 2 */
	0x0000, /* 082c04, 041602 * 2 */
	0x0000, /* 082c06, 041603 * 2 */
	0x407c, /* 082c08, 041604 * 2 */
	0x0000, /* 082c0a, 041605 * 2 */
	0x0000, /* 082c0c, 041606 * 2 */
	0x0000, /* 082c0e, 041607 * 2 */
	0x0000, /* 082c10, 041608 * 2 */
	0x0000, /* 082c12, 041609 * 2 */
	0x0000, /* 082c14, 04160a * 2 */
	0x0000, /* 082c16, 04160b * 2 */
	0x0000, /* 082c18, 04160c * 2 */
	0x0000, /* 082c1a, 04160d * 2 */
	0x0000, /* 082c1c, 04160e * 2 */
	0x0000, /* 082c1e, 04160f * 2 */
	0x0000, /* 082c20, 041610 * 2 */
	0x0000, /* 082c22, 041611 * 2 */
	0x0001, /* 082c24, 041612 * 2 */
	0x0000, /* 082c26, 041613 * 2 */
	0x0000, /* 082c28, 041614 * 2 */
	0x0000, /* 082c2a, 041615 * 2 */
	0x0000, /* 082c2c, 041616 * 2 */
	0x0000, /* 082c2e, 041617 * 2 */
	0x0000, /* 082c30, 041618 * 2 */
	0x0000, /* 082c32, 041619 * 2 */
	0x0000, /* 082c34, 04161a * 2 */
	0x4b00, /* 082c36, 04161b * 2 */
	0x0000, /* 082c38, 04161c * 2 */
	0x0000, /* 082c3a, 04161d * 2 */
	0x0000, /* 082c3c, 04161e * 2 */
	0x2000, /* 082c3e, 04161f * 2 */
	0x0000, /* 082c40, 041620 * 2 */
	0x0000, /* 082c42, 041621 * 2 */
	0x0000, /* 082c44, 041622 * 2 */
	0x0000, /* 082c46, 041623 * 2 */
	0x0000, /* 082c48, 041624 * 2 */
	0x0000, /* 082c4a, 041625 * 2 */
	0x0000, /* 082c4c, 041626 * 2 */
	0x0000, /* 082c4e, 041627 * 2 */
	0x402c, /* 082c50, 041628 * 2 */
	0x0d00, /* 082c52, 041629 * 2 */
	0x0001, /* 082c54, 04162a * 2 */
	0x0000, /* 082c56, 04162b * 2 */
	0x5198, /* 082c58, 04162c * 2 */
	0x0803, /* 082c5a, 04162d * 2 */
	0x0000, /* 082c5c, 04162e * 2 */
	0x0000, /* 082c5e, 04162f * 2 */
	0x0000, /* 082c60, 041630 * 2 */
	0x0000, /* 082c62, 041631 * 2 */
	0x0000, /* 082c64, 041632 * 2 */
	0x1b00, /* 082c66, 041633 * 2 */
	0x0000, /* 082c68, 041634 * 2 */
	0x0000, /* 082c6a, 041635 * 2 */
	0x0000, /* 082c6c, 041636 * 2 */
	0x0000, /* 082c6e, 041637 * 2 */
	0x5218, /* 082c70, 041638 * 2 */
	0x0803, /* 082c72, 041639 * 2 */
	0x0000, /* 082c74, 04163a * 2 */
	0x0000, /* 082c76, 04163b * 2 */
	0x0000, /* 082c78, 04163c * 2 */
	0x0000, /* 082c7a, 04163d * 2 */
	0x0000, /* 082c7c, 04163e * 2 */
	0x0000, /* 082c7e, 04163f * 2 */
	0x0000, /* 082c80, 041640 * 2 */
	0x0000, /* 082c82, 041641 * 2 */
	0x0000, /* 082c84, 041642 * 2 */
	0x4b00, /* 082c86, 041643 * 2 */
	0x0000, /* 082c88, 041644 * 2 */
	0x0000, /* 082c8a, 041645 * 2 */
	0x0000, /* 082c8c, 041646 * 2 */
	0x0400, /* 082c8e, 041647 * 2 */
	0x407c, /* 082c90, 041648 * 2 */
	0x0000, /* 082c92, 041649 * 2 */
	0x0000, /* 082c94, 04164a * 2 */
	0x0000, /* 082c96, 04164b * 2 */
	0x0000, /* 082c98, 04164c * 2 */
	0x0000, /* 082c9a, 04164d * 2 */
	0x0000, /* 082c9c, 04164e * 2 */
	0x0000, /* 082c9e, 04164f * 2 */
	0x0000, /* 082ca0, 041650 * 2 */
	0x0000, /* 082ca2, 041651 * 2 */
	0x0000, /* 082ca4, 041652 * 2 */
	0x0000, /* 082ca6, 041653 * 2 */
	0x0000, /* 082ca8, 041654 * 2 */
	0x0000, /* 082caa, 041655 * 2 */
	0x0001, /* 082cac, 041656 * 2 */
	0x0000, /* 082cae, 041657 * 2 */
	0x0000, /* 082cb0, 041658 * 2 */
	0x0000, /* 082cb2, 041659 * 2 */
	0x0000, /* 082cb4, 04165a * 2 */
	0x1b00, /* 082cb6, 04165b * 2 */
	0x0000, /* 082cb8, 04165c * 2 */
	0x0000, /* 082cba, 04165d * 2 */
	0x0000, /* 082cbc, 04165e * 2 */
	0x0400, /* 082cbe, 04165f * 2 */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b0s0_OFFSET */
	0x0400, /* DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b0s1_OFFSET */
	0x040e, /* DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b0s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b1s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b1s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_PreSequenceReg0b1s2_OFFSET */
	0x000b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b0s0_OFFSET */
	0x0480, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b0s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b0s2_OFFSET */
	0x0009, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b1s0_OFFSET */
	0x0308, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b1s1_OFFSET */
	0x0609, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b1s2_OFFSET */
	0x0028, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b2s0_OFFSET */
	0x8160, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b2s1_OFFSET */
	0x047c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b2s2_OFFSET */
	0x0098, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b3s0_OFFSET */
	0x0820, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b3s1_OFFSET */
	0x067e, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b3s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b4s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b4s1_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b4s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b5s0_OFFSET */
	0x00a8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b5s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b5s2_OFFSET */
	0x000a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b6s0_OFFSET */
	0x0370, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b6s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b6s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b7s0_OFFSET */
	0x8160, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b7s1_OFFSET */
	0x043c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b7s2_OFFSET */
	0x0009, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b8s0_OFFSET */
	0x0150, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b8s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b8s2_OFFSET */
	0x0070, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b9s0_OFFSET */
	0x0392, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b9s1_OFFSET */
	0x0039, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b9s2_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b10s0_OFFSET */
	0x039a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b10s1_OFFSET */
	0x0039, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b10s2_OFFSET */
	0x0309, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b11s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b11s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b11s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b12s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b12s1_OFFSET */
	0x0038, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b12s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b13s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b13s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b13s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b14s0_OFFSET */
	0x0398, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b14s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b14s2_OFFSET */
	0x0319, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b15s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b15s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b15s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b16s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b16s1_OFFSET */
	0x0038, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b16s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b17s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b17s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b17s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b18s0_OFFSET */
	0x0390, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b18s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b18s2_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b19s0_OFFSET */
	0x039a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b19s1_OFFSET */
	0x0039, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b19s2_OFFSET */
	0x0329, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b20s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b20s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b20s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b21s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b21s1_OFFSET */
	0x0038, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b21s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b22s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b22s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b22s2_OFFSET */
	0x0070, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b23s0_OFFSET */
	0x0392, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b23s1_OFFSET */
	0x0039, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b23s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b24s0_OFFSET */
	0x8160, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b24s1_OFFSET */
	0x04bc, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b24s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b25s0_OFFSET */
	0x013a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b25s1_OFFSET */
	0x00b9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b25s2_OFFSET */
	0x014b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b26s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b26s1_OFFSET */
	0x04b9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b26s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b27s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b27s1_OFFSET */
	0x00b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b27s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b28s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b28s1_OFFSET */
	0x04b9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b28s2_OFFSET */
	0x0020, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b29s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b29s1_OFFSET */
	0x00b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b29s2_OFFSET */
	0x0020, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b30s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b30s1_OFFSET */
	0x00b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b30s2_OFFSET */
	0x0005, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b31s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b31s1_OFFSET */
	0x00b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b31s2_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b32s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b32s1_OFFSET */
	0x00b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b32s2_OFFSET */
	0x055b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b33s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b33s1_OFFSET */
	0x04b9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b33s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b34s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b34s1_OFFSET */
	0x00b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b34s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b35s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b35s1_OFFSET */
	0x04b9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b35s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b36s0_OFFSET */
	0x0370, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b36s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b36s2_OFFSET */
	0x013b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b37s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b37s1_OFFSET */
	0x0699, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b37s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b38s0_OFFSET */
	0x0150, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b38s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b38s2_OFFSET */
	0x4000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b39s0_OFFSET */
	0x8518, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b39s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b39s2_OFFSET */
	0x1800, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b40s0_OFFSET */
	0x8510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b40s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b40s2_OFFSET */
	0x6000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b41s0_OFFSET */
	0x8500, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b41s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b41s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b42s0_OFFSET */
	0x02a0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b42s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b42s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b43s0_OFFSET */
	0x1880, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b43s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b43s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b44s0_OFFSET */
	0x82b0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b44s1_OFFSET */
	0x0438, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b44s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b45s0_OFFSET */
	0x00e0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b45s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b45s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b46s0_OFFSET */
	0x00e0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b46s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b46s2_OFFSET */
	0x000f, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b47s0_OFFSET */
	0x07c0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b47s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b47s2_OFFSET */
	0x000a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b48s0_OFFSET */
	0x0510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b48s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b48s2_OFFSET */
	0x000a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b49s0_OFFSET */
	0x0700, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b49s1_OFFSET */
	0x0449, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b49s2_OFFSET */
	0x000a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b50s0_OFFSET */
	0x0700, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b50s1_OFFSET */
	0x0459, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b50s2_OFFSET */
	0x000a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b51s0_OFFSET */
	0x0708, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b51s1_OFFSET */
	0x0459, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b51s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b52s0_OFFSET */
	0x0708, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b52s1_OFFSET */
	0x0449, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b52s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b53s0_OFFSET */
	0x84b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b53s1_OFFSET */
	0x0408, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b53s2_OFFSET */
	0x0ff8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b54s0_OFFSET */
	0x8410, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b54s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b54s2_OFFSET */
	0x7ff8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b55s0_OFFSET */
	0x8498, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b55s1_OFFSET */
	0x0438, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b55s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b56s0_OFFSET */
	0x8160, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b56s1_OFFSET */
	0x043c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b56s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b57s0_OFFSET */
	0x07c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b57s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b57s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b58s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b58s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b58s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b59s0_OFFSET */
	0x045a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b59s1_OFFSET */
	0x0089, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b59s2_OFFSET */
	0x0029, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b60s0_OFFSET */
	0x8160, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b60s1_OFFSET */
	0x047c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b60s2_OFFSET */
	0x00b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b61s0_OFFSET */
	0x0820, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b61s1_OFFSET */
	0x067e, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b61s2_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b62s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b62s1_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b62s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b63s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b63s1_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b63s2_OFFSET */
	0x00d8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b64s0_OFFSET */
	0x0820, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b64s1_OFFSET */
	0x067e, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b64s2_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b65s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b65s1_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b65s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b66s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b66s1_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b66s2_OFFSET */
	0x00f8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b67s0_OFFSET */
	0x0820, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b67s1_OFFSET */
	0x067e, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b67s2_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b68s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b68s1_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b68s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b69s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b69s1_OFFSET */
	0x0078, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b69s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b70s0_OFFSET */
	0x00a8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b70s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b70s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b71s0_OFFSET */
	0x0700, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b71s1_OFFSET */
	0x0449, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b71s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b72s0_OFFSET */
	0x0618, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b72s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b72s2_OFFSET */
	0x3ff8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b73s0_OFFSET */
	0x84b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b73s1_OFFSET */
	0x0408, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b73s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b74s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b74s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b74s2_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b75s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b75s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b75s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b76s0_OFFSET */
	0x0710, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b76s1_OFFSET */
	0x0449, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b76s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b77s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b77s1_OFFSET */
	0x0048, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b77s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b78s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b78s1_OFFSET */
	0x0048, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b78s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b79s0_OFFSET */
	0x0710, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b79s1_OFFSET */
	0x0449, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b79s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b80s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b80s1_OFFSET */
	0x0048, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b80s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b81s0_OFFSET */
	0x0710, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b81s1_OFFSET */
	0x0449, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b81s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b82s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b82s1_OFFSET */
	0x0048, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b82s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b83s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b83s1_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b83s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b84s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b84s1_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b84s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b85s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b85s1_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b85s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b86s0_OFFSET */
	0x8410, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b86s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b86s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b87s0_OFFSET */
	0x8498, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b87s1_OFFSET */
	0x0408, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b87s2_OFFSET */
	0x0005, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b88s0_OFFSET */
	0x0510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b88s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b88s2_OFFSET */
	0x0198, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b89s0_OFFSET */
	0x1000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b89s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b89s2_OFFSET */
	0x0009, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b90s0_OFFSET */
	0x03c0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b90s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b90s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b91s0_OFFSET */
	0x0510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b91s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b91s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b92s0_OFFSET */
	0x03c0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b92s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b92s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b93s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b93s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b93s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b94s0_OFFSET */
	0x0510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b94s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b94s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b95s0_OFFSET */
	0x1000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b95s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b95s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b96s0_OFFSET */
	0x02a0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b96s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b96s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b97s0_OFFSET */
	0x8160, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b97s1_OFFSET */
	0x049c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b97s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b98s0_OFFSET */
	0x07c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b98s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b98s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b99s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b99s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b99s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b100s0_OFFSET */
	0x1932, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b100s1_OFFSET */
	0x00d9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b100s2_OFFSET */
	0x0048, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b101s0_OFFSET */
	0x193a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b101s1_OFFSET */
	0x00d9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b101s2_OFFSET */
	0x0028, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b102s0_OFFSET */
	0x1932, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b102s1_OFFSET */
	0x01d9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b102s2_OFFSET */
	0x0028, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b103s0_OFFSET */
	0x193a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b103s1_OFFSET */
	0x01d9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b103s2_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b104s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b104s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b104s2_OFFSET */
	0x0020, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b105s0_OFFSET */
	0x1882, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b105s1_OFFSET */
	0x0009, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b105s2_OFFSET */
	0x000b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b106s0_OFFSET */
	0x0370, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b106s1_OFFSET */
	0x04f9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b106s2_OFFSET */
	0x013b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b107s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b107s1_OFFSET */
	0x06f9, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b107s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b108s0_OFFSET */
	0x02a0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b108s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b108s2_OFFSET */
	0x7800, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b109s0_OFFSET */
	0x8510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b109s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b109s2_OFFSET */
	0x4000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b110s0_OFFSET */
	0x8518, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b110s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b110s2_OFFSET */
	0x6000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b111s0_OFFSET */
	0x8500, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b111s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b111s2_OFFSET */
	0x000b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b112s0_OFFSET */
	0x0370, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b112s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b112s2_OFFSET */
	0x000d, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b113s0_OFFSET */
	0x07c0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b113s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b113s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b114s0_OFFSET */
	0x82b0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b114s1_OFFSET */
	0x0418, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b114s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b115s0_OFFSET */
	0x82b0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b115s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b115s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b116s0_OFFSET */
	0x0508, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b116s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b116s2_OFFSET */
	0x0005, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b117s0_OFFSET */
	0x07c0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b117s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b117s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b118s0_OFFSET */
	0x82b0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b118s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b118s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b119s0_OFFSET */
	0x82b0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b119s1_OFFSET */
	0x0418, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b119s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b120s0_OFFSET */
	0x8500, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b120s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b120s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b121s0_OFFSET */
	0x0510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b121s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b121s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b122s0_OFFSET */
	0x1900, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b122s1_OFFSET */
	0x0609, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b122s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b123s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b123s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b123s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b124s0_OFFSET */
	0x0508, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b124s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b124s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b125s0_OFFSET */
	0x07c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b125s1_OFFSET */
	0x0429, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b125s2_OFFSET */
	0x000a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b126s0_OFFSET */
	0x03c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b126s1_OFFSET */
	0x0629, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b126s2_OFFSET */
	0x0089, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b127s0_OFFSET */
	0x03d0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b127s1_OFFSET */
	0x0619, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b127s2_OFFSET */
	0x0003, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b128s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b128s1_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b128s2_OFFSET */
	0x0038, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b129s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b129s1_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b129s2_OFFSET */
	0x0089, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b130s0_OFFSET */
	0x03d0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b130s1_OFFSET */
	0x0609, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b130s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b131s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b131s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b131s2_OFFSET */
	0x0009, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b132s0_OFFSET */
	0x0150, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b132s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b132s2_OFFSET */
	0x016f, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b133s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b133s1_OFFSET */
	0x0619, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b133s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b134s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b134s1_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b134s2_OFFSET */
	0x017f, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b135s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b135s1_OFFSET */
	0x0619, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b135s2_OFFSET */
	0x0060, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b136s0_OFFSET */
	0x0138, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b136s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b136s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b137s0_OFFSET */
	0x8510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b137s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b137s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b138s0_OFFSET */
	0x02c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b138s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b138s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b139s0_OFFSET */
	0x8520, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b139s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b139s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b140s0_OFFSET */
	0x8050, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b140s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b140s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b141s0_OFFSET */
	0x8160, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b141s1_OFFSET */
	0x046c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b141s2_OFFSET */
	0x1ff8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b142s0_OFFSET */
	0x85d8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b142s1_OFFSET */
	0x0668, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b142s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b143s0_OFFSET */
	0x85f0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b143s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b143s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b144s0_OFFSET */
	0xa5f0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b144s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b144s2_OFFSET */
	0x0198, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b145s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b145s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b145s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b146s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b146s1_OFFSET */
	0x0068, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b146s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b147s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b147s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b147s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b148s0_OFFSET */
	0x85f0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b148s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b148s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b149s0_OFFSET */
	0xa5f0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b149s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b149s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b150s0_OFFSET */
	0x02c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b150s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b150s2_OFFSET */
	0x0028, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b151s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b151s1_OFFSET */
	0x0068, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b151s2_OFFSET */
	0x000a, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b152s0_OFFSET */
	0x0500, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b152s1_OFFSET */
	0x0669, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b152s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b153s0_OFFSET */
	0x8520, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b153s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b153s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b154s0_OFFSET */
	0x8530, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b154s1_OFFSET */
	0x0408, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b154s2_OFFSET */
	0x01ba, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b155s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b155s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b155s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b156s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b156s1_OFFSET */
	0x0068, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b156s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b157s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b157s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b157s2_OFFSET */
	0x0009, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b158s0_OFFSET */
	0x0500, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b158s1_OFFSET */
	0x0629, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b158s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b159s0_OFFSET */
	0x8530, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b159s1_OFFSET */
	0x0408, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b159s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b160s0_OFFSET */
	0x8510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b160s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b160s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b161s0_OFFSET */
	0x02c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b161s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b161s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b162s0_OFFSET */
	0x8050, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b162s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b162s2_OFFSET */
	0x0030, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b163s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b163s1_OFFSET */
	0x0068, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b163s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b164s0_OFFSET */
	0x8520, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b164s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b164s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b165s0_OFFSET */
	0x8328, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b165s1_OFFSET */
	0x046b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b165s2_OFFSET */
	0x01ca, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b166s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b166s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b166s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b167s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b167s1_OFFSET */
	0x0068, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b167s2_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b168s0_OFFSET */
	0x0100, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b168s1_OFFSET */
	0x0469, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b168s2_OFFSET */
	0x0ff8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b169s0_OFFSET */
	0x8328, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b169s1_OFFSET */
	0x046b, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b169s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b170s0_OFFSET */
	0x8520, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b170s1_OFFSET */
	0x0468, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b170s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b171s0_OFFSET */
	0x03c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b171s1_OFFSET */
	0x0629, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b171s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b172s0_OFFSET */
	0x0150, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b172s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b172s2_OFFSET */
	0x0002, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b173s0_OFFSET */
	0x0370, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b173s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b173s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b174s0_OFFSET */
	0x0400, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b174s1_OFFSET */
	0x040e, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b174s2_OFFSET */
	0x0030, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b175s0_OFFSET */
	0x82b0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b175s1_OFFSET */
	0x0408, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b175s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b176s0_OFFSET */
	0x02a0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b176s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b176s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b177s0_OFFSET */
	0x8168, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b177s1_OFFSET */
	0x040c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b177s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b178s0_OFFSET */
	0x0300, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b178s1_OFFSET */
	0x0419, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b178s2_OFFSET */
	0x0010, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b179s0_OFFSET */
	0x8160, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b179s1_OFFSET */
	0x040c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b179s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b180s0_OFFSET */
	0x07c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b180s1_OFFSET */
	0x0401, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b180s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b181s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b181s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b181s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b182s0_OFFSET */
	0x1880, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b182s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b182s2_OFFSET */
	0x4000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b183s0_OFFSET */
	0x8518, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b183s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b183s2_OFFSET */
	0x1800, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b184s0_OFFSET */
	0x8510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b184s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b184s2_OFFSET */
	0x6000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b185s0_OFFSET */
	0x8500, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b185s1_OFFSET */
	0x0439, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b185s2_OFFSET */
	0x000f, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b186s0_OFFSET */
	0x07c0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b186s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b186s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b187s0_OFFSET */
	0x02a0, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b187s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b187s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b188s0_OFFSET */
	0x0618, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b188s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b188s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b189s0_OFFSET */
	0x84b8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b189s1_OFFSET */
	0x0408, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b189s2_OFFSET */
	0x0ff8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b190s0_OFFSET */
	0x8410, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b190s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b190s2_OFFSET */
	0x7ff8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b191s0_OFFSET */
	0x8498, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b191s1_OFFSET */
	0x0408, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b191s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b192s0_OFFSET */
	0x07c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b192s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b192s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b193s0_OFFSET */
	0x8168, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b193s1_OFFSET */
	0x040c, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b193s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b194s0_OFFSET */
	0x0001, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b194s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b194s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b195s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b195s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b195s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b196s0_OFFSET */
	0x0004, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b196s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b196s2_OFFSET */
	0x0018, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b197s0_OFFSET */
	0x0300, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b197s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b197s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b198s0_OFFSET */
	0x0480, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b198s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b198s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b199s0_OFFSET */
	0x0510, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b199s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b199s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b200s0_OFFSET */
	0x8500, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b200s1_OFFSET */
	0x0409, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b200s2_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b201s0_OFFSET */
	0x07c8, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b201s1_OFFSET */
	0x0401, /* DWC_DDRPHYA_INITENG0_p0_SequenceReg0b201s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b0s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b0s1_OFFSET */
	0x0008, /* DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b0s2_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b1s0_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b1s1_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_PostSequenceReg0b1s2_OFFSET */
	0x0400, /* DWC_DDRPHYA_APBONLY0_SequencerOverride_OFFSET */
	0x0000, /* DWC_DDRPHYA_INITENG0_p0_StartVector0b0_OFFSET */
	0x0060, /* DWC_DDRPHYA_INITENG0_p0_StartVector0b4_OFFSET */
	0x006a, /* DWC_DDRPHYA_INITENG0_p0_StartVector0b8_OFFSET */
	0x0024, /* DWC_DDRPHYA_INITENG0_p0_StartVector0b9_OFFSET */
	0x0024, /* DWC_DDRPHYA_INITENG0_p0_StartVector0b10_OFFSET */
	0x00b5, /* DWC_DDRPHYA_INITENG0_p0_StartVector0b15_OFFSET */
	0x0000, /* DWC_DDRPHYA_MASTER0_p0_ACSMNopAddr_OFFSET */
	0x1601, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat0_OFFSET */
	0x4e39, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat1_OFFSET */
	0x1601, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat2_OFFSET */
	0x4e39, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat3_OFFSET */
	0x2717, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat4_OFFSET */
	0x5f4f, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat5_OFFSET */
	0x2717, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat6_OFFSET */
	0x5f4f, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat7_OFFSET */
	0x3828, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat8_OFFSET */
	0x7060, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat9_OFFSET */
	0x3828, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat10_OFFSET */
	0x7060, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat11_OFFSET */
	0x8484, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat12_OFFSET */
	0x8484, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat13_OFFSET */
	0x8484, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat14_OFFSET */
	0x8484, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat15_OFFSET */
	0x7471, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat16_OFFSET */
	0x7c79, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat17_OFFSET */
	0x7471, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat18_OFFSET */
	0x7c79, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat19_OFFSET */
	0x7875, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat20_OFFSET */
	0x807d, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat21_OFFSET */
	0x7875, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat22_OFFSET */
	0x807d, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat23_OFFSET */
	0x8281, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat24_OFFSET */
	0x8281, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat25_OFFSET */
	0x8281, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat26_OFFSET */
	0x8281, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat27_OFFSET */
	0x8383, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat28_OFFSET */
	0x8383, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat29_OFFSET */
	0x8383, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat30_OFFSET */
	0x8383, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat31_OFFSET */
	0x8384, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat32_OFFSET */
	0x8384, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat33_OFFSET */
	0x8384, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat34_OFFSET */
	0x8384, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat35_OFFSET */
	0x9785, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat36_OFFSET */
	0x9785, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat37_OFFSET */
	0xbbaa, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat38_OFFSET */
	0xbbaa, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat39_OFFSET */
	0x9798, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat40_OFFSET */
	0x9798, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat41_OFFSET */
	0xbbbc, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat42_OFFSET */
	0xbbbc, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat43_OFFSET */
	0xa298, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat44_OFFSET */
	0xa298, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat45_OFFSET */
	0xc4bc, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat46_OFFSET */
	0xc4bc, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat47_OFFSET */
	0xa9a3, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat48_OFFSET */
	0xa9a3, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat49_OFFSET */
	0xcbc5, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat50_OFFSET */
	0xcbc5, /* DWC_DDRPHYA_MASTER0_p0_AcsmPtrXlat51_OFFSET */
};

const struct ddr_phy_offset_value init_5_6400_single_pie = {
	.offset_array = (void*)phyinit_pie_offset,
	.value_array = (void*)phyinit_pie_value,
	.array_size = (uint32_t)ARRAY_SIZE(phyinit_pie_offset),
	.config_offset = 0,
	.total_size = (uint32_t)ARRAY_SIZE(phyinit_pie_offset),
};
