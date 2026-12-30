#include "kernel/shell.h"

cmd_t cmds[1024];

cmd_t make_cmd(uint8_t *name, uint8_t *help, cmd_fn function)
{
    cmd_t tmp;
    tmp.name = name;
    tmp.help = help;
    tmp.function = function;
    return tmp;
}

static int cmd_echo(uint16_t argc, uint8_t **argv)
{
    (void)argc;
    printf("%s\n", argv[0]);
    return 0;
}

void shell_init(void)
{
    cmds[0] = make_cmd("echo", "print arguments", cmd_echo);
}

void shell_main(uint8_t *word)
{
    uint8_t cmd[16];
    uint16_t argc;
    uint8_t *argv[16];
    argc = cmd_splid(word, cmd, 16, argv);
    shell_handle(cmd, argc, argv);
}

uint16_t cmd_splid(uint8_t *word, uint8_t *cmd, uint16_t max_argc, uint8_t **argv)
{
    uint16_t argc = 0;
    if (!*word) return 0;
    uint8_t is_quot = 0;
    uint8_t *pre_p;

    while (*word)
    {
        while (*word == ' ' || *word == '\t' || *word == '\r') word++;
        if (!*word || argc >= max_argc) break;

        if (argc != 0)
        {
            argv[argc - 1] = word;
        }

        argc++;

        while (*word && ((*word != ' ' && *word != '\t' && *word != '\r') || is_quot))
        {
            if (is_quot)
            {
                *pre_p = (*word == '\"') ? '\0' : *word;
            }

            if (*word == '\"') is_quot = !is_quot;
            if (argc == 1)
            {
                *cmd = *word;
                cmd++;
            }

            pre_p = word;
            word++;
        }

        if (*word) *word = '\0';
        if (*cmd) *cmd = '\0';
        word++;
    }

    return argc - 1;
}

void shell_handle(uint8_t *cmd, uint16_t argc, uint8_t **argv)
{
    for (size_t i = 0; i < 1024; i++)
    {
        if (!strcmp(cmd, cmds[i].name))
        {
            cmds[i].function(argc, argv);
        }
    }
}
