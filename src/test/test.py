import subprocess
import json
import os

file_url = os.path.dirname(os.path.abspath(__file__))
json_url = os.path.normpath(os.path.join(file_url, './test.json'))

with open(json_url, "r") as f:
    test_data = json.load(f)

    make_all = subprocess.run(["make", "all"])
    if make_all.returncode != 0:
        print("Compile error")
        exit(1)

    for testcase in test_data["test"]:
        arg_file = testcase["file"]
        if ("input" in testcase):
            input_str = testcase["input"]
        else:
            input_str = ""
        ret = subprocess.run(
            ["./lady", arg_file], capture_output=True, text=True, input=input_str)
        if ret.returncode != 0:
            print("runtime error", arg_file, input_str)
            exit(1)
        flag = True
        match_lines = str(testcase["match"]).splitlines()
        for i, line in enumerate(ret.stdout.splitlines()):
            if line != match_lines[i]:
                print(arg_file + "\n" + input_str + "\n is not match")
                print(ret.stdout)
                exit(1)
    print("OK")
