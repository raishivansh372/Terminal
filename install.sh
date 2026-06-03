#!/data/data/com.termux/files/usr/bin/bash

echo "====================================="
echo "      S OS TERMINAL INSTALLER"
echo "====================================="

pkg update -y
pkg upgrade -y

echo
echo "[*] Installing packages..."

pkg install clang android-tools termux-api git -y

echo
echo "[*] Compiling shell..."

clang myshell_ultimate.c -o myshell

chmod +x myshell

echo
echo "====================================="
echo "Installation completed."
echo
echo "Run using:"
echo "./myshell"
echo "====================================="
