.. _06_GPIOl:

06. GPIO
=========================

The following chapter describes all requirements for `GPIO`.

.. req-sw:: GPIO API
   :id: REQ_SW_QNXBSP_GPIO_01
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :derives: CB_840573
   :da_status: Submitted
   :da_verification_criteria: Verification through code review
   :da_cfr_index: Low
   :da_test_platform: Review
   :da_req_category: REQ

   The system shall  execute  /system/sbin/gpio, the driver will provide these APIs for application:
   
   int32_t gpio_get_direction(uint32_t gpio);
   
   int32_t gpio_get_value(uint32_t gpio);
   
   int32_t gpio_set_value(uint32_t gpio, int32_t value);
   
   int32_t gpio_direction_input(uint32_t gpio);
   
   int32_t gpio_direction_output(uint32_t gpio, int32_t value);
   
   int32_t gpio_request(uint32_t gpio);
   
   int32_t gpio_free(uint32_t gpio);
   
   int32_t gpio_config_intr_trigger_mode(uint32_t gpio, int32_t mode);
   
   int32_t gpio_enable_intr(uint32_t gpio, uint32_t enable_flag);
   
   int32_t gpio_to_irq(uint32_t gpio);
   
   int32_t gpio_clear_interrupt(uint32_t gpio);
   
   int32_t gpio_irq_status(uint32_t gpio);
   
   int32_t gpio_irq_register(uint32_t gpio_num, int mode, void (*handle)(void *), void *__arg);
   
   void gpio_irq_unregister(uint32_t gpio_num, uint32_t index);
   
   Applications should include the header file:
   
   #include <libgpio.h>

.. req-sw:: GPIO index
   :id: REQ_SW_QNXBSP_GPIO_02
   :da_safety_integrity: QM    
   :da_safety_relevance: No
   :da_security_relevance: No
   :derives: CB_276633
   :da_status: Submitted
   :da_verification_criteria: 1)Power on MPC4 and wait 30s for QNX OS start. 
                              2)Connect QNX console by UART serial port or ethernet SSH port. 
                              3)Using command "use gpio_debug" to get know how for detail verification
   :da_cfr_index: Low
   :da_test_platform: Debugger_HoL
   :da_req_category: REQ

   1. CAM_PINT: 480
   2. SENSOR4_ERR: 481
   3. SENSOR5_ERR: 482
   4. I2C0_SCL: 483
   5. I2C0_SDA: 484
   6. I2C1_SCL: 485
   7. I2C1_SDA: 486
   8. SPI0_CSN0: 487
   9. SPI0_CSN1: 488
   10. SPI0_SCLK: 489
   11. SPI0_MOSI: 490
   12. SPI0_MISO: 491
   13. I2C3_SCL: 492
   14. I2C3_SDA: 493
   15. SPI1_CSN0: 494
   16. SPI1_CSN1: 495
   17. SPI1_SCLK: 496
   18. SPI1_MOSI: 497
   19. SPI1_MISO: 498
   20. QSPI_HOLD_IO3: 499
   21. QSPI_SCK: 500
   22. QSPI_SO_IO1: 501
   23. QSPI_SI_IO0: 502
   24. QSPI_CSN: 503
   25. QSPI_WP_IO2: 504
   26. XTALO1_25M: 505
   27. EMMC_DATA4: 506
   28. EMMC_DATA5: 507
   29. EMMC_DATA6: 508
   30. EMMC_DATA7: 509
   31. EMMC_STRB: 510
   32. EMMC_CLK: 511
   33. EMMC_CMD: 457
   34. EMMC_DATA0: 458
   35. EMMC_DATA1: 459
   36. EMMC_DATA2: 460
   37. EMMC_DATA3: 461
   38. EMAC0_TX_EN: 462
   39. EMAC0_TX_D3: 463
   40. EMAC0_TX_D2: 464
   41. EMAC0_TX_CLK: 465
   42. EMAC0_TX_D1: 466
   43. EMAC0_TX_D0: 467
   44. EMAC0_RX_CLK: 468
   45. EMAC0_RX_DV: 469
   46. EMAC0_RX_D3: 470
   47. EMAC0_RX_D2: 471
   48. EMAC0_RX_D1: 472
   49. EMAC0_RX_D0: 473
   50. EMAC0_MDC: 474
   51. EMAC0_MDIO: 475
   52. UART0_TXD: 476
   53. UART0_RXD: 477
   54. PERI_RSTO: 478
   55. GNSS_INT: 479
   56. LPWM0_DOUT0: 449
   57. LPWM0_DOUT1: 450
   58. LPWM0_DOUT2: 451
   59. LPWM0_DOUT3: 452
   60. SENSOR0_ERR: 453
   61. SENSOR1_ERR: 454
   62. SENSOR2_ERR: 455
   63. SENSOR3_ERR: 456
