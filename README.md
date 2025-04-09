minishell/
├── Makefile
├── include/
│   ├── minishell.h
│   ├── parser.h
│   ├── executor.h
│   └── builtins.h
│
├── parser/
│   ├── parser.c
│   └── lexer.c
├── executor/
│   ├── executor.c
│   └── redirection.c
├── builtins/
│   ├── cd.c
│   ├── echo.c
│   ├── env.c
│   ├── export.c
│   ├── exit.c
│   └── pwd.c
└── utils/
│   ├── signals.c
│   ├── env_utils.c
│   └── string_utils.c
│   
├── main.c
│
└── README.md