#include <stdio.h>
#include <stdbool.h>

typedef enum
{
  PSH_LIT,
  PSH_REG,
  MOV,
  COPY,
  ADD,
  POP,
  CMP,
  PRINT,
  JMP,
  HLT
} InstructionSet;

typedef enum {
  A, B, C, D, E, F, IP, SP, LAST,
  NUM_OF_REGISTERS
} Registers;

char* print_register_name(int register_value) {
  switch (register_value) {
    case 0:
      return "A";
    case 1:
      return "B";
    case 2:
      return "C";
    case 3:
      return "D";
    case 4:
      return "E";
    case 5:
      return "F";
    case 6:
      return "IP";
    case 7:
      return "SP";
    case 8:
      return "LAST";
    default:
      return "Invalid register";
  }
}

int registers[NUM_OF_REGISTERS];

bool running = true;
int stack[256] = {0};
int program[] = {
  MOV, A, 1,
  MOV, B, 20,
  PRINT, A,
  CMP, A, B,
  HLT,
  PSH_LIT, 1,
  PSH_REG, A,
  ADD,
  COPY, A, LAST,
  PRINT, A,
  JMP, 8,
};

int fetch()
{
  return program[registers[IP]];
}

int main()
{
  registers[IP] = 0;
  registers[SP] = -1;
  while (running)
  {
    switch (fetch())
    {
      case HLT:
      {
        printf("halting...\n");
        running = false;
        break;
      }
      case JMP:
      {
        registers[IP]++;
        registers[IP] = program[registers[IP]] - 1;
        break;
      }
      case PRINT:
      {
        printf("%d\n", registers[program[++registers[IP]]]);
        break;
      }
      case PSH_LIT: 
      {
        registers[SP]++;
        stack[registers[SP]] = program[++registers[IP]];
        break;
      }
      case PSH_REG: 
      {
        registers[SP]++;
        stack[registers[SP]] = registers[program[++registers[IP]]];
        break;
      }
      case POP: 
      {
        if (registers[SP] == -1) {
          printf("no value in the stack\n");
          break;
        }
        int popped_value = stack[registers[SP]--];
        registers[LAST] = popped_value;
        break;
      }
      case ADD: 
      {
        int a = stack[registers[SP]--];
        int b = stack[registers[SP]--];
        registers[LAST] = b + a;
        break;
      }
      case MOV: 
      {
        int reg = program[++registers[IP]];
        int value = program[++registers[IP]];
        registers[reg] = value;
        break;
      }
      case COPY: 
      {
        int dest_reg = program[++registers[IP]];
        int source_reg = program[++registers[IP]];
        int value = registers[source_reg];
        registers[dest_reg] = value;
        break;
      }
      case CMP:
      {
        int value1 = registers[program[++registers[IP]]];
        int value2 = registers[program[++registers[IP]]];
        registers[LAST] = value1 - value2;
        if (registers[LAST] != 0) {
          switch(program[registers[IP] + 1]) {
            case PSH_LIT:
            case PSH_REG:
            {
              registers[IP] = registers[IP] + 2;
              break;
            }
            case MOV:
            case CMP:
            {
              registers[IP] = registers[IP] + 3;
              break;
            }
            default:
            {
              registers[IP] = registers[IP] + 1;
              break;
            }
          }
        }
        break;
      }
    }
    registers[IP]++;
  }
}
