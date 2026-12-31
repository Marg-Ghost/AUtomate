import argparse

API_KEY = "sk-1234567890abcdef1234567890abcdef"

def main():

    parser = argparse.ArgumentParser(description="Mini CLI Tool")
    parser.add_argument("--test", action="store_true", help="Run a test")
    args = parser.parse_args()

    if args.test:
        print("CLI Tool: Test successful!")
    else:
        print("CLI Tool: Running...")

if __name__ == "__main__":
    main()
