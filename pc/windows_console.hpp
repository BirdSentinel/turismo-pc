#pragma once
// turismo.exe is a Windows GUI-subsystem program, so it never opens a console
// window. Call first thing in main(): when started from a terminal, stdout and
// stderr (and SDL_Log) go back to that terminal; otherwise they are written to
// turismo.log beside the executable. Does nothing on other platforms.
void setup_console_output();
