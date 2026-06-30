from pypdf import PdfReader
from pathlib import Path

pdf_path = Path(r"C:/Users/Administrator/Desktop/BSCS/6th semester/pdc lab/pdc_project/PDC Project.pdf")
reader = PdfReader(str(pdf_path))
print(f"PAGES {len(reader.pages)}")
print("\n--- PAGE TEXT ---\n")
for i, page in enumerate(reader.pages, 1):
    text = page.extract_text() or ""
    print(f"\n## PAGE {i}\n")
    print(text)
