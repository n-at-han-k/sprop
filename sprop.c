#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <X11/Xlib.h>
#include <X11/Xatom.h>

static char *getatom(Atom atom);
static void setatom(Atom atom, char *value);

static Display *dpy;
static Window win;

int
main(int argc, char *argv[])
{
	Atom atom;
	char *value = NULL;

	dpy = XOpenDisplay(NULL);

	switch(argc) {
	case 4:
		value = argv[3];
	case 3:
		atom = XInternAtom(dpy, argv[2], True);
		win = atoi(argv[1]);
		break;
	case 2:
		if(!strcmp(argv[1], "-v")) {
			printf("sprop-"VERSION", © 2010 Connor Lane Smith\n");
			return 0;
		}
	default:
		fprintf(stderr, "usage: sprop <xid> <atom> [<value>] [-v]\n");
		return 1;
	}
	if(value)
		setatom(atom, value);
	else {
		if(!(value = getatom(atom))) {
			fprintf(stderr, "sprop: cannot get atom\n");
			return 1;
		}
		printf("%s\n", value);
		XFree(value);
	}
	XCloseDisplay(dpy);
	return 0;
}

char *
getatom(Atom atom)
{
	Atom adummy;
	int idummy;
	unsigned long ldummy;
	unsigned char *p = NULL;

	XGetWindowProperty(dpy, win, atom, 0, BUFSIZ, False, XA_STRING,
			&adummy, &idummy, &ldummy, &ldummy, &p);
	return (char *)p;
}

void
setatom(Atom atom, char *value)
{
	XChangeProperty(dpy, win, atom, XA_STRING, 8, PropModeReplace,
			(unsigned char *)value, strlen(value) + 1);
}
