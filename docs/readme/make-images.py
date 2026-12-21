# Prints docs/readme/index.html with Edge, a page an image, to docs/images/readme-<section>.png at twice its size.
# Needs PyMuPDF (pip install pymupdf)
import os
import pathlib
import re
import subprocess
import tempfile

import pymupdf

here = pathlib.Path(__file__).resolve().parent
names = re.findall(r'<section id="(\w+)"', (here / "index.html").read_text(encoding="utf-8"))
edge = pathlib.Path(os.environ["ProgramFiles(x86)"]) / "Microsoft/Edge/Application/msedge.exe"
with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as folder:
    pdf = pathlib.Path(folder) / "readme.pdf"
    subprocess.run([edge, "--headless", "--disable-gpu", f"--user-data-dir={folder}/edge", "--no-pdf-header-footer",
        "--virtual-time-budget=5000", f"--print-to-pdf={pdf}", (here / "index.html").as_uri()],
        check=True, capture_output=True, timeout=60)
    with pymupdf.open(pdf) as pages:
        assert len(pages) == len(names), f"{len(pages)} pages for {len(names)} sections"
        for name, page in zip(names, pages):
            image = page.get_pixmap(matrix=pymupdf.Matrix(2000 / page.rect.width, 2000 / page.rect.width))
            image.save(here.parent / "images" / f"readme-{name}.png")
            print(name, image.width, image.height)
