# cppskel v2

**Description**

This is a basic C++ project directory... I work on it to use it for my projects, so that I have a simple and reliable base (as much as I can do it so) to build on top.

I've switched from a simple `Makefile` to `meson`, and I like it a lot. I also like `make` for simple projects.

**Features**

All this elements are generic ones, entended to be adapted and upgraded to the needs of the project based on this *skeleton*.

- a simple arguments parser
- an init class to load a configuration file and set runtime variables
- a simple files manager to handle files... (read, write)
- a status and logging system, to share messages across different parts and events; I prefer this way than raising exceptions, unless there's an unrecoverable problem

**Note:** I'm a self taught programmer and I'm doing my best to follow C++ core guidelines and best practices, but there's a lot that I'm ignorant about, so if you see things you think should be modified/fixed/corrected/enhanced, please send a PR or contact me, it will be greatly appreciated!

![cppskel logo](./cppskel_logo-512x512.png)
