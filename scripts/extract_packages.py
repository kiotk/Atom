# coding:utf-8
#
# Copyright (c) Contributors to the Open 3D Engine Project.
# For complete copyright and license terms please see the LICENSE at the root of this distribution.
#
# SPDX-License-Identifier: Apache-2.0 OR MIT
#
#
# -------------------------------------------------------------------------

"""
extract_packages.py

Usage:
    python extract_packages.py <path_to_downloaded_packages> [--parallel true|false]

This script extracts all .tar.xz files from the given directory
into a 'packages' folder located in the parent directory (../3rdParty/packages).
If a folder already exists, it will be overwritten.
"""

import os
import sys
import tarfile
import shutil
import argparse
import time
from concurrent.futures import ThreadPoolExecutor, TimeoutError

def extract_file(file_path, target_dir):
    filename = os.path.basename(file_path)
    base_name = os.path.splitext(os.path.splitext(filename)[0])[0]
    extract_path = os.path.join(target_dir, base_name)

    try:
        if os.path.exists(extract_path):
            shutil.rmtree(extract_path)
        os.makedirs(extract_path)

        with tarfile.open(file_path, mode='r:xz') as tar:
            tar.extractall(path=extract_path, filter="data")
        print(f"Extracted: {filename} → {extract_path}")
    except Exception as e:
        print(f"Failed to extract {filename}: {e}")

def extract_tar_xz_files(source_dir, target_dir, parallel=False):
    if not os.path.exists(target_dir):
        os.makedirs(target_dir)

    # tar.xz
    files = [
        os.path.join(source_dir, f)
        for f in os.listdir(source_dir)
        if f.endswith('.tar.xz')
    ]

    if parallel:
        parallel_count = max(2, os.cpu_count() // 2)
        with ThreadPoolExecutor(max_workers=parallel_count) as executor:
            futures = [executor.submit(extract_file, file_path, target_dir) for file_path in files]
            try:
                for future in futures:
                    future.result()
            except KeyboardInterrupt:
                print("\nAborted. Please wait, cancelling threads... ")
                for future in futures:
                    future.cancel()
                sys.exit(130)
    else:
        for file_path in files:
            extract_file(file_path, target_dir)

if __name__ == "__main__":
    try:
        parser = argparse.ArgumentParser(description="Extract .tar.xz packages.")
        parser.add_argument("path_to_downloaded_packages", help="Directory containing .tar.xz files")
        parser.add_argument("--parallel", default="true", choices=["true", "false"], help="Enable parallel extraction")
        args = parser.parse_args()

        source_directory = args.path_to_downloaded_packages
        parallel_mode = args.parallel.lower() == "true"

        if not os.path.isdir(source_directory):
            print(f"Error: '{source_directory}' is not a valid directory.")
            sys.exit(1)

        script_dir = os.path.dirname(os.path.abspath(__file__))
        parent_dir = os.path.dirname(script_dir)
        target_directory = os.path.join(parent_dir, '3rdParty', 'packages')

        start_time = time.time()
        extract_tar_xz_files(source_directory, target_directory, parallel=parallel_mode)
        end_time = time.time()

        elapsed = end_time - start_time
        print(f"\nCompleted in {elapsed:.2f} seconds.")
        sys.exit(0)
    except KeyboardInterrupt:
        print("\nI guess you're not a fan of these archives!")
        sys.exit(130)
