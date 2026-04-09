# CMake generated Testfile for 
# Source directory: /home/pcsdocker/Data/lezione1/esercitazione4
# Build directory: /home/pcsdocker/Data/lezione1/esercitazione4/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[bubblesort]=] "bubblesort_test.cpp")
set_tests_properties([=[bubblesort]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/pcsdocker/Data/lezione1/esercitazione4/CMakeLists.txt;10;add_test;/home/pcsdocker/Data/lezione1/esercitazione4/CMakeLists.txt;0;")
add_test([=[insertionsort]=] "/home/pcsdocker/Data/lezione1/esercitazione4/build/insertionsort_test")
set_tests_properties([=[insertionsort]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/pcsdocker/Data/lezione1/esercitazione4/CMakeLists.txt;12;add_test;/home/pcsdocker/Data/lezione1/esercitazione4/CMakeLists.txt;0;")
add_test([=[selectionsort]=] "/home/pcsdocker/Data/lezione1/esercitazione4/build/selectionsort_test")
set_tests_properties([=[selectionsort]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/pcsdocker/Data/lezione1/esercitazione4/CMakeLists.txt;14;add_test;/home/pcsdocker/Data/lezione1/esercitazione4/CMakeLists.txt;0;")
