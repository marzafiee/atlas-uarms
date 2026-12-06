# Saves a PNG of an SVG file using Chromium (2x scale).
import sys, re, asyncio
from playwright.async_api import async_playwright
async def main(svg, png, scale):
    text = open(svg).read()
    m = re.search(r'viewBox="0 0 ([\d.]+) ([\d.]+)"', text)
    w, h = float(m.group(1)), float(m.group(2))
    async with async_playwright() as p:
        b = await p.chromium.launch(executable_path="/usr/local/bin/chromium")
        pg = await b.new_page(viewport={"width": int(w), "height": int(h)}, device_scale_factor=scale)
        await pg.set_content(f'<html><body style="margin:0">{text}</body></html>')
        await pg.screenshot(path=png, full_page=False)
        await b.close()
asyncio.run(main(sys.argv[1], sys.argv[2], float(sys.argv[3]) if len(sys.argv) > 3 else 2))
