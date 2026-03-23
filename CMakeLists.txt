cmake_minimum_required(VERSION 3.10)
project(BileteUntold)

# Set C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(BileteUntold
    main.cpp
    bilet.h
    bilet.cpp
    repository.h
    repository.cpp
    FileRepository.h
    FileRepository.cpp
    service.h
    service.cpp
    ui.h
    ui.cpp
    exceptii.h
    validator.h
    validator.cpp
    test.h
    test.cpp
)
