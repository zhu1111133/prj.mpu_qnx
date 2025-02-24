#!/bin/sh

IRQ_LATENCY_PATH="/sys/kernel/debug/kutf_tests/irq/irq_default/irq_latency/0"
KUTF_MODULE="kutf"
MALI_KUTF_IRQ_TEST_MODULE="mali_kutf_irq_test"

modprobe $KUTF_MODULE
modprobe $MALI_KUTF_IRQ_TEST_MODULE

TEST_RUN=$(cat "$IRQ_LATENCY_PATH/run")

echo -n "echo"
echo -e "Return Message:\n******RunMessageStart******\n\n$TEST_RUN\n\n******RunMessageEnd******\n"

echo "$TEST_RUN" | grep "KUTF_RESULT_PASS"

rmmod $MALI_KUTF_IRQ_TEST_MODULE
rmmod $KUTF_MODULE