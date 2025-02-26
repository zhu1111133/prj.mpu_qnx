import jsons
from dataclasses import dataclass, field
from typing import List


@dataclass
class CryptoProvider(object):
    name: str = ""
    instance_specifiers: List[str] = field(default_factory=list)

    def to_json(self):
        return jsons.dumps(self)
