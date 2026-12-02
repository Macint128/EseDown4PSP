cmake_minimum_required(VERSION 3.16)
project(ESE_TJA_Downloader C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(ESE_Downloader
    main.c
    src/ui.c
    src/net.c
    src/gitea.c
    src/storage.c
)

target_include_directories(ESE_Downloader PRIVATE include)

target_compile_options(ESE_Downloader PRIVATE
    -O2 -G0 -Wall -Wextra
)

target_link_libraries(ESE_Downloader PRIVATE
    pspdebug
    pspdisplay
    pspctrl
    pspkernel
    pspnet
    pspnet_inet
    pspnet_apctl
    psphttp
    psphttps
    pspiofilemgr
    psputility
)


# Package the executable as a PSP EBOOT.PBP.
create_pbp_file(
    TARGET ESE_Downloader
    ICON_PATH NULL
    BACKGROUND_PATH NULL
    PREVIEW_PATH NULL
    TITLE "ESE TJA Downloader"
    VERSION 01.00
)
