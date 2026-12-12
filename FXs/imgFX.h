#ifndef IMGFX_H
#define IMGFX_H

void hline(unsigned char *framebuffer, int dimFB, int width);
void xorfx(unsigned char *framebuffer, int dimFB, int width);
void saturate(unsigned char *framebuffer, int dimFB, int width);
void bug(unsigned char *framebuffer, int dimFB, int width);
void nintendo3ds_fx(unsigned char *framebuffer, int dimFB, int width);
void soft_ghostfx(unsigned char *framebuffer, int dimFB, int width);
void hard_ghostfx(unsigned char *framebuffer, int dimFB, int width);
void granuly(unsigned char *framebuffer, int dimFB, int width);
void blacknoise(unsigned char *framebuffer, int dimFB, int width);
void hugedistortion(unsigned char *framebuffer, int dimFB, int width);
void CRTglitch(unsigned char *framebuffer, int dimFB, int width);
void nofx(unsigned char *framebuffer, int dimFB, int width);
void strange_burn(unsigned char *framebuffer, int dimFB, int width);
void vline(unsigned char *framebuffer, int dimFB, int width);
void UnstableColorz(unsigned char *framebuffer, int dimFB, int width);
void CircuitBendingBeLike(unsigned char *framebuffer, int dimFB, int width);
void CircuitBending2(unsigned char *framebuffer, int dimFB, int width);
void NextXor(unsigned char *framebuffer, int dimFB, int width);
void NextXor2(unsigned char *framebuffer, int dimFB, int width);
void CreepyDark(unsigned char *framebuffer, int dimFB, int width);
void ReverzeBuffer(unsigned char *framebuffer, int dimFB, int width);
void AnalogMixVHS(unsigned char *framebuffer, int dimFB, int width);
void AnalogDarkCRT(unsigned char *framebuffer, int dimFB, int width);
void AnalogStrangeStuff(unsigned char *framebuffer, int dimFB, int width);
void AnalogStrangeStuff2(unsigned char *framebuffer, int dimFB, int width);

#endif