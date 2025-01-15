import os
import subprocess
import sys
import time

def configure_wer(dump_folder):
    """Configures Windows Error Reporting (WER) to capture crash dumps."""

    try:
        subprocess.run(['reg', 'add', r'HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting', '/v', 'Disabled', '/t', 'REG_DWORD', '/d', '0', '/f'], check=True)
        subprocess.run(['reg', 'add', r'HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting', '/v', 'DontShowUI', '/t', 'REG_DWORD', '/d', '0', '/f'], check=True)
        subprocess.run(['reg', 'add', r'HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps', '/v', 'DumpFolder', '/t', 'REG_EXPAND_SZ', '/d', dump_folder, '/f'], check=True)
        subprocess.run(['reg', 'add', r'HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps', '/v', 'DumpCount', '/t', 'REG_DWORD', '/d', '10', '/f'], check=True)
        subprocess.run(['reg', 'add', r'HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting\LocalDumps', '/v', 'DumpType', '/t', 'REG_DWORD', '/d', '2', '/f'], check=True)
        print("WER configured successfully.")
    except subprocess.CalledProcessError as e:
        print(f"Error configuring WER: {e}")
        sys.exit(1)


def disable_wer():
    """Disables Windows Error Reporting (WER)."""

    try:
        subprocess.run(['reg', 'add', r'HKLM\SOFTWARE\Microsoft\Windows\Windows Error Reporting', '/v', 'Disabled', '/t', 'REG_DWORD', '/d', '1', '/f'], check=True)
        print("WER disabled.")
    except subprocess.CalledProcessError as e:
        print(f"Error disabling WER: {e}")


def terminate_process_tree(pid):
    """Terminates a process and its child processes using taskkill."""
    try:
        print(f"Attempting to terminate process tree for PID: {pid}")
        # /t terminates the specified process and any child processes
        # /f forcefully terminates the process
        subprocess.run(['taskkill', '/f', '/t', '/pid', str(pid)], check=True)
        print(f"Successfully terminated process tree for PID: {pid}")

    except subprocess.CalledProcessError as e:
        print(f"Error terminating process tree for PID {pid}: {e}")
    except Exception as e:
        print(f"An unexpected error occured while terminating process tree: {e}")

def execute_command_with_retries(command, retries=3):
    """Executes a command with retries and checks for crash dumps."""

    dump_folder = os.environ.get("DumpFolder", r"C:\TEMP")
    initial_delay = 2  # Initial delay in seconds
    max_delay = 16  # Maximum delay in seconds

    for attempt in range(retries):
        print(f"Executing command: {' '.join(command)}")
        try:
            process = subprocess.Popen(command, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
            stdout, stderr = process.communicate()

            if process.returncode == 0:
                print("Command succeeded.")
                check_for_dumps(dump_folder, command[0])
                return process.returncode
            else:
                print(f"Command failed with return code: {process.returncode}")

                if attempt < retries - 1:
                    delay = min(initial_delay * (2 ** attempt), max_delay)
                    print(f"Command failed, retrying in {delay} seconds ({retries - 1 - attempt} retries remaining)...")
                    time.sleep(delay)

                else:
                  print("Command failed after multiple retries.")
                  check_for_dumps(dump_folder, command[0])
                  terminate_process_tree(process.pid)
                  return process.returncode

        except FileNotFoundError:
            print(f"Command not found: {command[0]}")
            return 127
        except Exception as e:
          print(f"An unexpected error occured: {e}")
          if 'process' in locals():
            terminate_process_tree(process.pid)
          return 1
    return 1


def check_for_dumps(dump_folder, command_name):
    """Checks for crash dumps in the specified folder."""

    print(f"Checking for crash dumps in {dump_folder}...")
    try:
        dump_files = [f for f in os.listdir(dump_folder) if f.endswith('.dmp') and command_name.lower() in f.lower()]
        if dump_files:
            print("Crash dump found!")
            for dump_file in dump_files:
                print(f"  - {dump_file}")
            # Add logic here to report the crash dump (e.g., upload to a server, etc.)
        else:
            print("No crash dump found.")
    except FileNotFoundError:
        print(f"Dump folder not found: {dump_folder}")


if __name__ == "__main__":
    dump_folder = os.environ.get("DumpFolder", r"C:\TEMP")
    configure_wer(dump_folder)

    command = sys.argv[1:]
    return_code = execute_command_with_retries(command)

    disable_wer()

    sys.exit(return_code)