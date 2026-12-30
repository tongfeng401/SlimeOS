#ifndef SHELL_H
#define SHELL_H

#include "kernel/stdint.h"
#include "kernel/stdio.h"

typedef int (*cmd_fn)(uint16_t argc, uint8_t **argv);

typedef struct 
{
    uint8_t *name;
    uint8_t *help;
    cmd_fn function;
}__attribute__((packed))cmd_t;

cmd_t make_cmd(uint8_t *name, uint8_t *help, cmd_fn function);
void shell_init(void);
void shell_main(uint8_t *word);
uint16_t cmd_splid(uint8_t *word, uint8_t *cmd, uint16_t max_argc, uint8_t **argv);
void shell_handle(uint8_t *cmd, uint16_t argc, uint8_t **argv);

#endif