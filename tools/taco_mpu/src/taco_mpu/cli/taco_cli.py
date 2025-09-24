#!/usr/bin/env python3
"""
Copyright (C) 2025 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

import logging
import os
from pathlib import Path

import click
import taco
import yaml

import taco_mpu


class DefaultCommandGroup(click.Group):
    """allow a default command for a group"""

    def command(self, *args, **kwargs):
        default_command = kwargs.pop('default_command', False)
        if default_command and not args:
            kwargs['name'] = kwargs.get('name', '<>')
        decorator = super(
            DefaultCommandGroup, self).command(*args, **kwargs)

        if default_command:
            def new_decorator(f):
                cmd = decorator(f)
                self.default_command = cmd.name
                return cmd

            return new_decorator

        return decorator

    def resolve_command(self, ctx, args):
        try:
            # test if the command parses
            return super(
                DefaultCommandGroup, self).resolve_command(ctx, args)
        except click.UsageError:
            # command did not parse, assume it is the default command
            args.insert(0, self.default_command)
            return super(
                DefaultCommandGroup, self).resolve_command(ctx, args)

# ------------------------------------------------------------------------------
# Command Line Interface
# ------------------------------------------------------------------------------
@click.group(cls=DefaultCommandGroup, invoke_without_command=True)
@click.option("--version", is_flag=True, help="Show the version of Taco.")
def taco_cli(*, version: bool) -> None:
    """Taco Project cli entry point."""
    local_keytab = Path(__file__).parents[5] / "local.keytab"
    temp_keytab = Path("/tmp/local.keytab")
    if local_keytab.exists():
        temp_keytab.write_bytes(local_keytab.read_bytes())

        local_kafka = Path(__file__).parents[3] / "kafka_local.yaml"
        temp_kafka = Path("/tmp/kafka_local.yaml")
        if local_kafka.exists():
            temp_kafka.write_bytes(local_kafka.read_bytes())
            os.environ["KAFKA_FILE"] = str(temp_kafka.resolve())

    if version:
        logging.info(taco.__version__)


@taco_cli.command("gtest")
@click.option("-v", "--variant", required=True, help="Variant to execute gTest for")
@click.option("-tp", "--test-plan", required=False, help="Path to the test plan file.")
@click.option("-ts", "--test-suite", required=False, help="Path to the test suite folder.")
@click.option("-f", "--filter-values", required=False, help="Filter to use on the dataframe.")
@click.option("-p", "--preset", required=True, help="Preset to execute gTest with")
@click.option("--no-upload", required=False, is_flag=True, default=False, help="Filter to use on the dataframe.")
def gtest_command(
    variant: str,
    test_plan: str | None,
    test_suite: str | None,
    filter_values: str | None,
    preset: str,
    no_upload: bool,
) -> None:
    """Execute gTest using the provided variant, test-plan and filter.

    Example usage:
        taco gtest -v example \
            -tp test/test_management/test_plans/example/example.tp.yaml \
            -ts test/test_management/test_suites/example \
            -f "{\"test_env\": \"gTest\", \"query\": \"id.str.contains('AvoidViolationWithBorder')\"}"
            -p ut_gcc_example_Release

    Args:
        variant (str): Variant to execute gTest for.
        test_plan (str): Path to the test plan file.
        test_suite (str): Path to the test suite folder.
        filter_values (str): Filter to use on the dataframe.
    """
    test_plan, test_suite, filter_values = sanitize_input(test_plan, test_suite, filter_values)

    taco_mpu.GTestRunner().set_parameters(
        variant=variant,
        test_plan=test_plan,
        test_suite=test_suite,
        filter_str=filter_values,
        preset=preset,
        upload=False if no_upload else True,
    ).run()
    clean_kafka_files()


@taco_cli.command("fast-j")
@click.option("-v", "--variant", required=True, help="Variant to execute FAST for")
@click.option("-tp", "--test-plan", required=False, help="Path to the test plan file.")
@click.option("-ts", "--test-suite", required=False, help="Path to the test suite folder.")
@click.option("-f", "--filter-values", required=False, help="Filter to use on the dataframe.")
@click.option("-n", "--node", required=False, help="Node to execute FAST on.")
@click.option("--no-upload", required=False, is_flag=True, default=False, help="Filter to use on the dataframe.")
def fast_command(
    variant: str,
    test_plan: str | None,
    test_suite: str | None,
    filter_values: str | None,
    node: str | None,
    no_upload: bool,
) -> None:
    """Execute FAST using the provided variant, test-plan and filter.

    Example usage:
        taco fast-j -v example \
            -tp test/test_management/test_plans/example/example.tp.yaml \
            -ts test/test_management/test_suites/example \
            -f "{\"test_env\": \"CANoe\", \"query\": \"id.str.contains('AvoidViolationWithBorder')\"}" \
            -n KOR-C-0195J_MPC4_FAST

    Args:
        variant (str): Variant to execute FAST for.
        test_plan (str): Path to the test plan file.
        test_suite (str): Path to the test suite folder.
        filter_values (str): Filter to use on the dataframe.
    """
    test_plan, test_suite, filter_values = sanitize_input(test_plan, test_suite, filter_values)

    taco_mpu.FAST_Jenkins_Runner().set_parameters(
        variant=variant,
        test_plan=test_plan,
        test_suite=test_suite,
        filter_str=filter_values,
        node=node,
        upload=False if no_upload else True,
    ).run()
    clean_kafka_files()


@taco_cli.command("fast")
@click.option("-v", "--variant", required=True, help="Variant to execute FAST for")
@click.option("-tp", "--test-plan", required=False, help="Path to the test plan file.")
@click.option("-ts", "--test-suite", required=False, help="Path to the test suite folder.")
@click.option("-f", "--filter-values", required=False, help="Filter to use on the dataframe.")
@click.option("--no-upload", required=False, is_flag=True, default=False, help="Filter to use on the dataframe.")
@click.option("--ct-conf-paths", required=False, default="", help="Path to the CT configuration files.")
@click.option("--ci-params", required=False, default='""', help="CI parameters as JSON string.")
@click.option("--branch", required=False, default="develop", help="Branch to use for pipeline files.")
def fast_command(
    variant: str,
    test_plan: str | None,
    test_suite: str | None,
    filter_values: str | None,
    no_upload: bool,
    ct_conf_paths: str,
    ci_params: str,
    branch: str,
) -> None:
    """Execute FAST using the provided variant, test-plan and filter.

    Example usage:
        az devops login --organization https://dev.azure.com/bosch-sofa-mpc4/

        taco fast -v example \
            -tp test/test_management/test_plans/example/example.tp.yaml \
            -ts test/test_management/test_suites/example \
            -f "{\"test_env\": \"CANoe\", \"query\": \"id.str.contains('AvoidViolationWithBorder')\"}"

    Args:
        variant (str): Variant to execute FAST for.
        test_plan (str): Path to the test plan file.
        test_suite (str): Path to the test suite folder.
        filter_values (str): Filter to use on the dataframe.
    """
    test_plan, test_suite, filter_values = sanitize_input(test_plan, test_suite, filter_values)

    if ct_conf_paths and (ct_conf_paths == "None" or ct_conf_paths.strip() in ['""', ""]):
        ct_conf_paths = "https://portal-fastdx.cs.boschdevcloud.com/api/shares/configurations:686fcefbd7b77e89e3553eef:local:latest"
    if ci_params and ci_params.strip() == '""':
        ci_params = {}
    else:
        ci_params = yaml.safe_load(ci_params)

    taco_mpu.FAST_ADO_Runner().set_parameters(
        variant=variant,
        test_plan=test_plan,
        test_suite=test_suite,
        filter_str=filter_values,
        upload=False if no_upload else True,
        ct_conf_paths=ct_conf_paths,
        ci_params=ci_params,
        branch=branch,
    ).run()
    clean_kafka_files()


@taco_cli.command("publish")
def publish_command() -> None:
    """Upload Sphinx Needs to the Kafka topic."""
    taco_mpu.NeedsPublisher.publish_sphinx_needs()
    clean_kafka_files()


@taco_cli.command("manual")
@click.option("-v", "--variant", required=True, help="Variant to update Test Outcomes for")
@click.option("-tp", "--test-plan", required=False, help="Path to the test plan file.")
@click.option("-ts", "--test-suite", required=False, help="Path to the test suite folder.")
@click.option("-f", "--filter-values", required=False, help="Filter to use on the dataframe.")
@click.option("--no-upload", required=False, is_flag=True, default=False, help="Filter to use on the dataframe.")
def manual_command(
    variant: str,
    test_plan: str | None,
    test_suite: str | None,
    filter_values: str | None,
    no_upload: bool
) -> None:
    """Execute manual testing using the provided variant, test-plan and filter.

    Example usage:
        taco manual -v example \
            -tp test/test_management/test_plans/example/example.tp.yaml \
            -ts test/test_management/test_suites/example \
            -f "{\"query\": \"id.str.contains('COMPONENT')\"}"

    Args:
        variant (str): Variant to execute manual testing for.
        test_plan (str): Path to the test plan file.
        test_suite (str): Path to the test suite folder.
        filter_values (str): Filter to use on the dataframe.
    """
    test_plan, test_suite, filter_values = sanitize_input(test_plan, test_suite, filter_values)
    taco_mpu.ManualTestRunner().set_parameters(
        variant=variant,
        test_plan=test_plan,
        test_suite=test_suite,
        filter_str=filter_values,
        upload=False if no_upload else True,
    ).run()
    clean_kafka_files()


@taco_cli.command("update")
@click.option("-v", "--variant", required=True, help="Variant to update Test Outcomes for")
@click.option("-f", "--filter-values", required=True, help="Filter to use on the dataframe.")
@click.option("-tp", "--test-plan", required=False, help="Path to the test plan file.")
@click.option("-ts", "--test-suite", required=False, help="Path to the test suite folder.")
@click.option("--no-upload", required=False, is_flag=True, default=False, help="Filter to use on the dataframe.")
def update_command(
    variant: str,
    filter_values: str | None,
    test_plan: str | None,
    test_suite: str | None,
    no_upload: bool,
) -> None:
    """Update the Test Outcome of any test case matching the passed filter.

    Example usage:
        taco update -v example -f "{\"id\": \"TEST_CASE_SW___Example_COMPONENT_3, TEST_CASE_SW___Example_COMPONENT_4\"}"

    Args:
        variant (str): Variant to update test outcomes for.
        filter_values (str): Filter to use on the dataframe.
        test_plan (str): Path to the test plan file.
        test_suite (str): Path to the test suite folder.

    """
    test_plan, test_suite, filter_values = sanitize_input(test_plan, test_suite, filter_values)
    taco_mpu.ManualUpdateRunner().set_parameters(
        variant=variant,
        test_plan=test_plan,
        test_suite=test_suite,
        filter_str=filter_values,
        upload=False if no_upload else True,
    ).run()
    clean_kafka_files()


def sanitize_input(
    test_plan: str | None, test_suite: str | None, filter_values: str | None
) -> tuple[
    str | None,
    str | None,
    str | None,
]:
    """Sanitize input values.

    Args:
        test_plan (str | None): Path to the test plan file.
        test_suite (str | None): Path to the test suite folder.
        filter_values (str | None): Filter to use on the dataframe.
    """
    # Sanitize test-plan
    if test_plan and (test_plan == "None" or test_plan.strip() in ['""', ""]):
        test_plan = None
    if test_plan:
        test_plan = test_plan.replace("\\", "/")
    # Sanitize test-suite
    if test_suite and (test_suite == "None" or test_suite.strip() in ['""', ""]):
        test_suite = None
    if test_suite:
        test_suite = test_suite.replace("\\", "/")
    # Sanitize filter
    if filter_values and filter_values.strip() == '""':
        filter_values = None
    if filter_values is None:
        filter_values = ""
    return test_plan, test_suite, filter_values


def clean_kafka_files() -> None:
    """Remove temporary kafka files."""
    temp_keytab = Path("/tmp/local.keytab")
    if temp_keytab.exists():
        temp_keytab.unlink()
    temp_kafka = Path("/tmp/kafka_local.yaml")
    if temp_kafka.exists():
        temp_kafka.unlink()


if __name__ == "__main__":
    taco_cli()
