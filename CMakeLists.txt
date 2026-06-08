cmake_minimum_required(VERSION 3.10)
project(PasswordManagerProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(password_manager
    src/main.cpp
    src/CryptoEngine.cpp
    src/PasswordRecord.cpp
    src/WebsiteRecord.cpp
    src/AppRecord.cpp
    src/Serializer.cpp
    src/AuditLogger.cpp
    src/PasswordManager.cpp
)
