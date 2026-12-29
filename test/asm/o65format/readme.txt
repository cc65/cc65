o65format tests:
----------------

These tests make sure that the ld65 output is correct regarding the O65
fileformat spec, v1.3.1, as of
https://github.com/fachat/o65/blob/main/fileformat.adoc

For this, an extra tool o65check is created. That tool checks the format of
the .o65 file by trying to parse it correctly. If it encounters a problem, it
exit with an error code. Otherwise, it exits with return code 0.


In order for a test to be executed, you need three files per test:

- <TESTNAME>.s       - the source code
- <TESTNAME>.config  - the LD65 config file
- <TESTNAME>.o65-ref - a "reference file"

The <TESTNAME> filename part should identify the test.


The .o65-ref file must exist in order for a test to be assembled and executed.
Its file format is rather simple. It is a text file which contains a "command"
part, a colon, and then some parameters, as needed. The command must start in
the first column - thus, no identation is allowed. The case of the command
matters.

The parameters are split by spaces. If there is a need for a space character
to be part of a parameter, the parameter must be incloded in quotation marks
("..."). A backslash before a character means that it has to be added "as is",
without any special meaning. So, \" can be used to add a quotation mark into a
parameter.

If a parameter can be a value, you can specify binary values (starting with a
digit 1..9), an octal value (starting with digit 0) or a hexadecimal value
(starting with 0x).


At the time of this writing, the following commands are supported:
- FILENAME: "<filename>"
  - checks that the filename that is included in the o65 file is as given.
  - has exactly 1 string parameter.
  - Example:
      FILENAME: "<my-test-program>.o65"

- ASSEMBLER: "<assemblername>"
  - checks that the assembler that is included in the o65 file is as given.
  - has exactly 1 string parameter.
  - Example:
      ASSEMBLER: "<my-ld65-with-version>"
  - Remark: In most cases, it does not make sense to include this because
    the assember might be version specific

- AUTHOR: "<author name>"
  - checks that the author that is included in the o65 file is as given.
  - has exactly 1 string parameter.
  - Example:
      AUTHOR: "<name of the author>"
  - Remark: In most cases, it does not make sense to include this because
    the assember might be version specific

- CREATIONDATE: "<date in assembler specific syntax>"
  - checks that the creation date that is included in the o65 file is as given.
  - has exactly 1 string parameter.
  - Example:
      CREATIONDATE: "<date>"
  - Remark: In most cases, it does not make sense to include this because
    the creation date is highly volatile

- OS: <value>
  - checks the OS identifcation number in the o65 is as expected.
  - has exactly 1 numerical parameter.
  - Example:
      OS: 1

- EXTERNALSCOUNT: <value>
  - checks that the number of externals in the o65 is as expected.
  - has exactly 1 numerical parameter
  - Example:
      EXTERNALSCOUNT: 3

- GLOBALSCOUNT: <value>
  - checks that the number of globals, that is, exported values in the o65 is as expected.
  - has exactly 1 numerical parameter
  - Example:
      GLOBALSCOUNT: 3

- EXTERNAL: "<name>"
  - checks that an external with the name <name> is referenced in the o65
  - has exactly 1 string parameter.
  - Example:
      EXTERNAL: "Imported"

- GLOBAL: "<name>"
  - checks that a global with the name <name> is specified in and thus,
    exported from the o65
  - has exactly 1 string parameter.
  - Example:
      GLOBAL: "Exported"


- RELOC_TEXT: <base> <type> <seg> <index> <lower>
  - checks that a relocation entry for the text segment with the value exists
    in the o65 file.
  - that is, at address <base>, there must be a value of type <type> that has
    to be adjusted, referencing segment <seg>, giving the index (number of
    EXTERNAL) <index> and the lower byte- or word-value <lower>.
    If there is no <index> and/or no <lower>, the correspondig value must be
    marked with a dash ("-") instead
  - has exactly 5 numerical parameter
  - Example:
      RELOC_TEXT: 0x1234 0x40 0x00 11 0xAB

- RELOC_DATA: <base> <type> <seg> <index> <lower>
  - like RELOC_TEXT, but for the data segment

- RELOC_TEXT_RAW: <count> [<byte0>] [<byte1>] [byte2] [...] [byte count-1]
  - checks the a relocation entry for the text segment exists with exactly the
    byte given. That is, the raw bytes of the entry must match.
  - the first parameter <count> gives the number of byte that follow. This
    must match the number of byte in the relocation entry. The next byte
    define the exact data bytes that should be in the relocation entry.
  - other than with RELOC_TEXT, the order matters: The RELOC_TEXT_RAW entries
    must start with the first entry, and give all subsequent entries in the
    order in which they appear in the o65 file.
  - Example:
      RELOC_TEXT_RAW: 0x05   0x03 0x40 0x00 0x00 0xAB

- RELOC_DATA_RAW: <count> [<byte0>] [<byte1>] [byte2] [...] [byte count-1]
  - like RELOC_TEXT_RAW, but for the data segment



XA65
====

As the assembler xa65 is the de-facto standard of the o65 file format, the
subdirectory xa65/ also includes a Makefile "Makefile.xa65" that builds the
test with the xa65 assembler. This way, one can test of the test cases are
even valid.

Unfortunately, there are some differences between xa65 and the combo ca65/ld65
that must be taken into account:

- ld65 needs a config file to generate an o65 file; xa65 does not, so the
  .config file is ignored
- xa65 exports all labels automatically. With ld65, only the labels that are
  given in the .config file (and mentioned in .export in the .s file) are
  exported.


Thus, there is a Makefile xa65/Makefile that does does some preprocessing:

- In the .s file, every .export statement is deleted (as it is not understood
  by xa65 and produces an error)

- xa65 does not automatically generate a filename or an OS identification

- In the .o65-ref.in file in xa65/, before the command, you can give a label
  that tells if the line is valid for ca65/ld65, or for xa65. For this, write
  the following before the command, starting at the first column (without the
  quotation marks):
  - "#LD65# " for lines that are specific for ca65/ld65
  - "#XA65# " for lines that are specific for xa65

Please, make sure to use only assembler instructions that are recognized by
both xa65 and ca65.


In order to make the ca65 tests self-contained, please check in the .o65-ref
files for the ca65 assembler, so the Makefile in xa65/ does not have to be
called.


Remarks:
========

The command o65check contains a parser for o65 files. However, it is not meant
for long-term running, only for the tests. Thus, it has restrictions:

- if an error occurs, it just exit()s without doing any cleanup. This is done
  so that an error does not get unnoticed because the o65check program forgets
  to test a return value of a function. Otherwise, we would need tests for the
  o65check program.

- even if no errors occurs, memory management consist only of memory
  allocation, but not of free() ing memory.
