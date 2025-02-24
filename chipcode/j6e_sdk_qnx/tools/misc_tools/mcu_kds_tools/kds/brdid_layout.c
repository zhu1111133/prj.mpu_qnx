/*
 * Horizon Robotics Matrix 6E A Sample board's board id is LSB_valueA
 *
 *
 *  Little Endian
 *  ┌───────────────┬───────────────┐
 *  │               │               │
 *  │               │               │
 *  │               │               │
 *  │     LSB       │      MSB      │
 *  │               │               │
 *  │    adc-ch1    │     adc-ch0   │
 *  │               │               │
 *  │               │               │
 *  └───────────────┴───────────────┘
 * For example, board id 0x4D use command:"make LSB=0x4 MSB=0xD"
 */
#ifndef MSB
    #define MSB 0x0
#endif
#ifndef LSB
    #define LSB 0x0
#endif

const unsigned int __attribute__ ((section (".boardid_layout_MSB"))) midtrimA_MSB = MSB; 
const unsigned int __attribute__ ((section (".boardid_layout_LSB"))) midtrimA_LSB = LSB; 
