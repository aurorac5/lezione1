# CMake generated Testfile for 
# Source directory: /home/pcsdocker/Data/lezione1/esercitazione5
# Build directory: /home/pcsdocker/Data/lezione1/esercitazione5/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[mergesort]=] "mergesort_test.cpp")
set_tests_properties([=[mergesort]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/pcsdocker/Data/lezione1/esercitazione5/CMakeLists.txt;10;add_test;/home/pcsdocker/Data/lezione1/esercitazione5/CMakeLists.txt;0;")
add_test([=[quicksort]=] "/home/pcsdocker/Data/lezione1/esercitazione5/build/quicksort_test")
set_tests_properties([=[quicksort]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/pcsdocker/Data/lezione1/esercitazione5/CMakeLists.txt;12;add_test;/home/pcsdocker/Data/lezione1/esercitazione5/CMakeLists.txt;0;")
