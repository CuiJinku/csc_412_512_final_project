#! /bin/bash

# **********************************************************
# Copyright (c) 2020 Xuhpclab. All rights reserved.
# Licensed under the MIT License.
# See LICENSE file for more information.
# **********************************************************

CUR_DIR=$(cd "$(dirname "$0")";pwd)

echo -e "remake..."
$CUR_DIR/DrCCTProf/scripts/build_tool/remake.sh
cp $CUR_DIR/DrCCTProf/logs/remake* $CUR_DIR/logs/remake.log

echo -e "make test..."
$CUR_DIR/scripts/make_tests.sh
