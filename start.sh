ASSEMBLER=./assembler
LINKER=./linker
EMULATOR=./emulator

${ASSEMBLER} -o main.o nivo-a/main.s
${ASSEMBLER} -o math.o nivo-a/math.s
${ASSEMBLER} -o ivt.o nivo-a/ivt.s
${ASSEMBLER} -o isr_reset.o nivo-a/isr_reset.s
${ASSEMBLER} -o isr_terminal.o nivo-a/isr_terminal.s
${ASSEMBLER} -o isr_timer.o nivo-a/isr_timer.s
${ASSEMBLER} -o isr_user0.o nivo-a/isr_user0.s
${LINKER} -hex -o program.hex ivt.o math.o main.o isr_reset.o isr_terminal.o isr_timer.o isr_user0.o
${EMULATOR} program.hex