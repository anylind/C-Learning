#include "field_print.h"

void pe_machine(const unsigned char *header) {
  uint64_t decode_machine;
  if (!make_sure_endianess(header, 2, 0x12, &decode_machine))
    return;

  uint16_t machine = (uint16_t)decode_machine;

  printf("  Machine:                           ");
  switch (machine) {
  case 0x00:
    printf("No specific instruction set\n");
    break;
  case 0x01:
    printf("AT&T WE 32100\n");
    break;
  case 0x02:
    printf("SPARC\n");
    break;
  case 0x03:
    printf("Intel 80386\n");
    break;
  case 0x04:
    printf("Motorola 68000 (M68k)\n");
    break;
  case 0x05:
    printf("Motorola 88000 (M88k)\n");
    break;
  case 0x06:
    printf("Intel MCU\n");
    break;
  case 0x07:
    printf("Intel 80860\n");
    break;
  case 0x08:
    printf("MIPS\n");
    break;
  case 0x09:
    printf("IBM System/370\n");
    break;
  case 0x0A:
    printf("MIPS RS3000 Little-endian\n");
    break;
  case 0x0F:
    printf("Hewlett-Packard PA-RISC\n");
    break;
  case 0x11:
    printf("Fujitsu VPP500\n");
    break;
  case 0x12:
    printf("Enhanced instruction set SPARC\n");
    break;
  case 0x13:
    printf("Intel 80960\n");
    break;
  case 0x14:
    printf("PowerPC\n");
    break;
  case 0x15:
    printf("PowerPC (64-bit)\n");
    break;
  case 0x16:
    printf("S390, including S390x\n");
    break;
  case 0x17:
    printf("IBM SPU/SPC\n");
    break;
  case 0x24:
    printf("NEC V800\n");
    break;
  case 0x25:
    printf("Fujitsu FR20\n");
    break;
  case 0x26:
    printf("TRW RH-32\n");
    break;
  case 0x27:
    printf("Motorola RCE\n");
    break;
  case 0x28:
    printf("Arm (up to Armv7/AArch32)\n");
    break;
  case 0x29:
    printf("Digital Alpha\n");
    break;
  case 0x2A:
    printf("SuperH\n");
    break;
  case 0x2B:
    printf("SPARC Version 9\n");
    break;
  case 0x2C:
    printf("Siemens TriCore embedded processor\n");
    break;
  case 0x2D:
    printf("Argonaut RISC Core\n");
    break;
  case 0x2E:
    printf("Hitachi H8/300\n");
    break;
  case 0x2F:
    printf("Hitachi H8/300H\n");
    break;
  case 0x30:
    printf("Hitachi H8S\n");
    break;
  case 0x31:
    printf("Hitachi H8/500\n");
    break;
  case 0x32:
    printf("IA-64\n");
    break;
  case 0x33:
    printf("Stanford MIPS-X\n");
    break;
  case 0x34:
    printf("Motorola ColdFire\n");
    break;
  case 0x35:
    printf("Motorola M68HC12\n");
    break;
  case 0x36:
    printf("Fujitsu MMA Multimedia Accelerator\n");
    break;
  case 0x37:
    printf("Siemens PCP\n");
    break;
  case 0x38:
    printf("Sony nCPU embedded RISC processor\n");
    break;
  case 0x39:
    printf("Denso NDR1 microprocessor\n");
    break;
  case 0x3A:
    printf("Motorola Star*Core processor\n");
    break;
  case 0x3B:
    printf("Toyota ME16 processor\n");
    break;
  case 0x3C:
    printf("STMicroelectronics ST100 processor\n");
    break;
  case 0x3D:
    printf("Advanced Logic Corp. TinyJ embedded processor family\n");
    break;
  case 0x3E:
    printf("AMD x86-64\n");
    break;
  case 0x3F:
    printf("Sony DSP Processor\n");
    break;
  case 0x40:
    printf("Digital Equipment Corp. PDP-10\n");
    break;
  case 0x41:
    printf("Digital Equipment Corp. PDP-11\n");
    break;
  case 0x42:
    printf("Siemens FX66 microcontroller\n");
    break;
  case 0x43:
    printf("STMicroelectronics ST9+ 8/16-bit microcontroller\n");
    break;
  case 0x44:
    printf("STMicroelectronics ST7 8-bit microcontroller\n");
    break;
  case 0x45:
    printf("Motorola MC68HC16 Microcontroller\n");
    break;
  case 0x46:
    printf("Motorola MC68HC11 Microcontroller\n");
    break;
  case 0x47:
    printf("Motorola MC68HC08 Microcontroller\n");
    break;
  case 0x48:
    printf("Motorola MC68HC05 Microcontroller\n");
    break;
  case 0x49:
    printf("Silicon Graphics SVx\n");
    break;
  case 0x4A:
    printf("STMicroelectronics ST19 8-bit microcontroller\n");
    break;
  case 0x4B:
    printf("Digital VAX\n");
    break;
  case 0x4C:
    printf("Axis Communications 32-bit embedded processor\n");
    break;
  case 0x4D:
    printf("Infineon Technologies 32-bit embedded processor\n");
    break;
  case 0x4E:
    printf("Element 14 64-bit DSP Processor\n");
    break;
  case 0x4F:
    printf("LSI Logic 16-bit DSP Processor\n");
    break;
  case 0x8C:
    printf("TMS320C6000 Family\n");
    break;
  case 0xAF:
    printf("MCST Elbrus e2k\n");
    break;
  case 0xB7:
    printf("Arm 64-bits (Armv8/AArch64)\n");
    break;
  case 0xDC:
    printf("Zilog Z80\n");
    break;
  case 0xF3:
    printf("RISC-V\n");
    break;
  case 0xF7:
    printf("Berkeley Packet Filter\n");
    break;
  case 0x101:
    printf("WDC 65C816\n");
    break;
  case 0x102:
    printf("LoongArch\n");
    break;
  default:
    printf("Unknown machine: 0x%04x\n", (unsigned int)machine);
    break;
  }
}
