from importlib.resources import files
from pathlib import Path

import pulsar_py


def main() -> None:
    resourcePath = Path(str(files("pulsar_py") / "resources"))
    env = pulsar_py.BatchedEnvironment("ExampleBatch", resourcePath, 64, 14, 1 / 16)

    # observations = env.observations

    while True:
        env.stepAll()