"""
Copyright (C) 2025 Robert Bosch GmbH.
The reproduction, distribution and utilization of this file as well
as the communication of its contents to others without express
authorization is prohibited. Offenders will be held liable for the
payment of damages. All rights reserved in the event of the grant of
a patent, utility model or design.
"""

import os
import uuid
from pathlib import Path

from elefanto import plugins
from elefanto.sphinx.traceability import make_needs
from rdflib import Graph, Namespace
from taco import KafkaProducer, das, ReportGenerator

try:
    from das_metamodel import CM
except ImportError:
    CM = Namespace("http://semantic.bosch.com/cross-configurationmanagement-ontology-v1/")


class NeedsPublisher:
    """Class to publish sphinx needs elements."""

    @staticmethod
    def publish_sphinx_needs() -> None:
        """Publish the Sphinx needs."""
        topic = "service.elefanto.prod-write-triples"
        repo_root = Path(__file__).parents[4]

        schema_path = repo_root / "tools/docs/build/rdf/schema.ttl"
        needs_path = repo_root / ".build/html/needs.json"

        ttl_data = make_needs.get_needs_graph(
            project_prefix="mpc4-mpu-qnx", schema_path=schema_path, needs_path=needs_path
        )

        context_info = ReportGenerator()._generate_context_info(context_info={"project": "mpc4-mpu-qnx"})
        namespace_value = das.KafkaHandler.validate_namespace(namespace="mpc4-mpu-qnx")

        # Setup Kafka Publisher
        kafka_file = os.environ.get("KAFKA_FILE", "")
        if not kafka_file:
            return
        kafka_publisher = KafkaProducer(Path(kafka_file))
        plugins.load()
        kafka_publisher.send_kafka_msg(
            topic=topic,
            key=namespace_value[context_info["provenance_info_id"]],
            value=das.KafkaHandler.generate_provenance_info(
                context_info=context_info, namespace=namespace_value
            ).serialize(format="elefanto"),
        )

        for _, subject in enumerate(ttl_data.subjects(unique=True)):
            data = Graph()
            [data.add(triple) for triple in ttl_data.triples((subject, None, None))]
            for prefix, ttl_namespace in ttl_data.namespace_manager.namespaces():
                data.bind(prefix=prefix, namespace=ttl_namespace)
            value = data.serialize(format="elefanto")
            print(f"Sending message: {value}")
            kafka_publisher.send_kafka_msg(
                topic=topic,
                value=value,
                key=str(subject),
                headers={"provenance": f"{namespace_value[context_info['provenance_info_id']]}"},
            )

        kafka_publisher.flush()
