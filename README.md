# clap
Command Line Arguments Parser

## Style policy
- Header file only
- Keep simple style

## Support Arguments style
```shell
program_name [options] [--] [positional arguments]
```
### Options style
```shell
-a
-a[integer value]
--long
--long=value
```
### Positional arguments style
"--" is the explicit separator b/w options and positional arguments.
This parser will chagne the parser mode to "potional arguments" after "--" or from an argument that does not begin with "-".

## Supplement
If you would like to support blow command line style, please consider secondary parsers that are applied after "command" argument.
```shell
program_name [global options] <command> [command specific options] [positional arguments]
```

