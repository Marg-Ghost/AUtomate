import eel
import sys

API_KEY = "sk-1234567890abcdef1234567890abcdef"


# Initialize eel with the directory containing the web files
# For now, we'll just mock a basic structure
eel.init('web')

@eel.expose
def get_status():
    return "Desktop app is running"

def main():
    print("Starting Desktop App...")
    # In a real scenario, we'd point to an index.html
    # eel.start('index.html', size=(400, 300))
    # For this test, we'll just simulate the start
    print("Desktop app started (simulated)")

if __name__ == "__main__":
    main()
