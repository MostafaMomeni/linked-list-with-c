savedcmd_platform.mod := printf '%s\n'   platform.o | awk '!x[$$0]++ { print("./"$$0) }' > platform.mod
