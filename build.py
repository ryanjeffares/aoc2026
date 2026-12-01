import argparse
import subprocess


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("-c", "--config", default="Debug", choices=["Debug", "Release"])
    parser.add_argument("-r", "--run", action="store_true")
    args = parser.parse_args()

    subprocess.run(
        ["cmake", "-B", "build", "-S", ".", f"-DCMAKE_BUILD_TYPE={args.config}"],
        check=True,
    )
    subprocess.run(
        ["cmake", "--build", "build", "--config", args.config],
        check=True,
    )
    subprocess.run(
        ["compdb-vs", "--config", args.config],
        check=True,
    )

    if args.run:
        subprocess.run([f"build/{args.config}/aoc2023.exe"], check=True)


if __name__ == "__main__":
    main()
