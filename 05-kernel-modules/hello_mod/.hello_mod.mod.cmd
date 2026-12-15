savedcmd_hello_mod.mod := printf '%s\n'   hello_mod.o | awk '!x[$$0]++ { print("./"$$0) }' > hello_mod.mod
