/mnt/c/msys64/mingw64/bin/qemu-system-x86_64.exe \
    -machine q35 \
    -m 1024 \
    -smp 2 \
    -cdrom "$(wslpath -w "$PWD/template.iso")" \
    -boot order=d