import argparse
import shutil
from pathlib import Path


def copy_file(source: Path, destination: Path) -> None:
    if not source.is_file():
        raise FileNotFoundError(f"Firmware file not found: {source}")
    shutil.copy2(source, destination)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Stage U7 firmware and PenGPT weights on a MicroSD card."
    )
    parser.add_argument("--card", required=True, type=Path, help="MicroSD card mount point")
    parser.add_argument("--firmware", required=True, type=Path, help="U7 application .bin")
    parser.add_argument("--weights", type=Path, help="Optional PenGPT weights .bin")
    args = parser.parse_args()

    card = args.card.resolve()
    if not card.is_dir():
        parser.error(f"MicroSD card path is not a directory: {card}")

    firmware_dir = card / "firmware_u7"
    firmware_dir.mkdir(parents=True, exist_ok=True)

    copy_file(args.firmware.resolve(), firmware_dir / "u7_pengpt.bin")
    if args.weights:
        copy_file(args.weights.resolve(), firmware_dir / "pengpt_weights.bin")

    for done_name in ("u7_pengpt.done", "pengpt_weights.done"):
        done_file = firmware_dir / done_name
        if done_file.exists():
            done_file.unlink()

    print(f"Staged U7 firmware at {firmware_dir / 'u7_pengpt.bin'}")
    if args.weights:
        print(f"Staged PenGPT weights at {firmware_dir / 'pengpt_weights.bin'}")
    print("The existing completed-marker files were cleared, so U3 will update U7.")


if __name__ == "__main__":
    main()
