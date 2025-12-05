#ifndef PROGRAM_H
#define PROGRAM_H

/* Initialize program rendering state. width/height are the GL viewport size. */
void Program_Init(int width, int height);

/* Render a single frame (does not swap buffers). */
void Program_Render(void);

/* Cleanup any resources allocated by the program. */
void Program_Shutdown(void);

#endif /* PROGRAM_H */
