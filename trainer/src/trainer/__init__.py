from importlib.resources import files
from pathlib import Path

import pulsar_py
import torch

torch.set_printoptions(linewidth=120, precision=5, sci_mode=False)


def main() -> None:
    device = torch.device("cuda" if torch.cuda.is_available() else "cpu")
    print(f"Using device: {torch.cuda.get_device_name(device) if torch.cuda.is_available() else 'CPU'}")

    resourcePath = Path(str(files("pulsar_py") / "resources"))
    env = pulsar_py.BatchedEnvironment("ExampleBatch", resourcePath, 64, 14, 1 / 16)

    observations = env.observations

    print(f"Observations shape: {observations.shape}")

    while True:
        env.stepAll()
        print(f"First observation: {observations[0]}")
