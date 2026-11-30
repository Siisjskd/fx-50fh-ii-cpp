"""Draw the application's original calculator icon and package Windows sizes."""
from PIL import Image, ImageDraw

scale = 4
image = Image.new('RGBA', (256 * scale, 256 * scale))
draw = ImageDraw.Draw(image)
def rect(box, radius, fill, outline=None, width=1):
    x0,y0,x1,y1 = (int(v * scale) for v in box)
    def rounded(x0,y0,x1,y1,r,color):
        r=max(0,min(r,(x1-x0)//2,(y1-y0)//2))
        draw.rectangle((x0+r,y0,x1-r,y1),fill=color)
        draw.rectangle((x0,y0+r,x1,y1-r),fill=color)
        for x in (x0,x1-2*r):
            for y in (y0,y1-2*r): draw.ellipse((x,y,x+2*r,y+2*r),fill=color)
    r=radius*scale
    if outline:
        rounded(x0,y0,x1,y1,r,outline)
        t=width*scale
        rounded(x0+t,y0+t,x1-t,y1-t,max(0,r-t),fill)
    else: rounded(x0,y0,x1,y1,r,fill)

# A simplified, recognisable calculator silhouette that remains legible at 16 px.
rect((42, 7, 214, 249), 25, '#313941')
rect((48, 12, 208, 243), 21, '#e1e5e2', '#99a5a0', 3)
rect((62, 28, 194, 88), 8, '#485b52')
rect((67, 33, 189, 83), 5, '#c6d3bc')
for x, y, width, height in [(126, 47, 7, 23), (141, 45, 21, 5), (156, 50, 6, 19), (141, 68, 21, 5)]:
    rect((x,y,x+width,y+height),2,'#37463e')
rect((67, 101, 93, 118), 7, '#e67836')
rect((100, 101, 126, 118), 7, '#e67836')
rect((148, 97, 184, 123), 10, '#69746f')
for row in range(4):
    for col in range(4):
        x = 63 + col * 34
        y = 130 + row * 25
        rect((x, y, x + 27, y + 19), 6, '#30383e' if col != 3 else '#5c6666')
image = image.resize((256, 256), Image.LANCZOS)
image.save('calculator-icon-preview.png')
image.save('calculator.ico', format='ICO', sizes=[(16,16),(20,20),(24,24),(32,32),(40,40),(48,48),(64,64),(128,128),(256,256)])
