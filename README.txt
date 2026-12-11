# Windows環境，Qt使用Msys2的libusb的CMAKE設定

# 安裝 msys2-x86_64-20261120.exe
https://www.msys2.org/

# msys2 整合進 Windows Terminal
https://www.msys2.org/docs/terminals/

# msys2 update
pacman -Syu

# package update
pacman -Su

# install libusb (UCRT64 version)
pacman -S mingw-w64-ucrt-x86_64-libusb

#查詢安裝情況
pacman -Ss libusb
