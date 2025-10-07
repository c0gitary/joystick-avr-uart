import sys
import subprocess

if((__name__ == "__main__") and (len(sys.argv) == 2)):
    if(sys.argv[1] == "rx"):
        print(subprocess.run("Notepads.exe receiver/test.txt", capture_output=True, text=True, shell=True).stdout)
    elif(sys.argv[1] == "tx")
        print(subprocess.run("Notepads.exe receiver/test.txt", capture_output=True, text=True, shell=True).stdout)
    input()