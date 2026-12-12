# Bare-metal interrupt and device drivers
RV64 machine-mode firmware for QEMU virt. Assembly trap entry preserves caller-saved integer registers; C implements polled 16550 UART transmit, CLINT timer and software interrupts, global and per-source masking, pending delivery and simultaneous software/timer priority checks. CI cross-compiles and runs QEMU, validates exact UART output and uploads scenario coverage.
## Reproduce
Install gcc-riscv64-unknown-elf and qemu-system-misc on Ubuntu and follow .github/workflows/ci.yml.
## Scope
Single hart, machine mode, no nested interrupts, UART RX, PLIC external interrupts or physical hardware. Priority test targets QEMU virt machine software versus timer interrupt ordering. Coverage is scenario-based.
