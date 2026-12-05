import argparse
import shutil
import subprocess


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("-c", "--config", default="Debug", choices=["Debug", "Release"])
    args = parser.parse_args()

    subprocess.run(
        ["cmake", "-B", "build", "-S", ".", f"-DCMAKE_BUILD_TYPE={args.config}"],
        check=True,
    )
    subprocess.run(
        ["cmake", "--build", "build", "--config", args.config],
        check=True,
    )

    if shutil.which("compdb-vs") is not None:
        subprocess.run(
            ["compdb-vs", "--config", args.config],
            check=True,
        )


if __name__ == "__main__":
    main()
