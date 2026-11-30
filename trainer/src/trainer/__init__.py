import datetime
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

    numEnvs = env.batchSize() * env.numBatches()

    durationSecs = 5
    totalEnvTicks = 0
    startTime = datetime.datetime.now()

    while (datetime.datetime.now() - startTime).total_seconds() < durationSecs:
        env.stepAll()
        totalEnvTicks += numEnvs

    averageTickRate = totalEnvTicks / durationSecs
    print(f"Stepped {totalEnvTicks} times in {durationSecs} seconds, {averageTickRate} steps/sec ({averageTickRate * (1 / 16)}x realtime)")
