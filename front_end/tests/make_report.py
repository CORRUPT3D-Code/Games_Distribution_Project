# make_report.py
#
# This makes the PDF test report.
# It reads test_results.txt (what the tests printed when "make test" ran) and
# turns it into a table that shows every test that ran, what it is checking,
# and if it got the expected output for each account type.
#
# How to run it:   python3 tests/make_report.py test_results.txt Test_Report.pdf
# You need reportlab for this (sudo apt install python3-reportlab, or pip install reportlab)

import sys
from datetime import date

from reportlab.lib import colors
from reportlab.lib.pagesizes import letter, landscape
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.units import inch
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, PageBreak

results_file = sys.argv[1]
pdf_file = sys.argv[2]

# the order we want things to show up in
ACCOUNT_TYPES = ["admin", "full_standard", "buy_standard", "sell_standard"]
ACCOUNT_NAMES = {
    "admin": "Admin (AA)",
    "full_standard": "Full-standard (FS)",
    "buy_standard": "Buy-standard (BS)",
    "sell_standard": "Sell-standard (SS)",
}

# some colours so the table looks nice
DARK = colors.HexColor("#1f2a44")
LIGHT = colors.HexColor("#eef1f7")
GREEN = colors.HexColor("#d4f4dd")
GREEN_TEXT = colors.HexColor("#146c2e")
RED = colors.HexColor("#fbd9d7")
RED_TEXT = colors.HexColor("#a1231b")
GREY_LINE = colors.HexColor("#c5cbd8")

# ---------------------------------------------------------------------------
# Step 1: read the results file
# Each result line looks like this (the | splits it up):
# RESULT|Buy|test_add_funds|buyGame()|purpose...|admin|success|PASS|note
# ---------------------------------------------------------------------------
tests = []          # list of tests in the order they ran
test_lookup = {}    # (category, test name) -> the test's info

with open(results_file, encoding="utf-8") as f:
    for line in f:
        line = line.rstrip("\n")
        if not line.startswith("RESULT|"):
            continue
        parts = line.split("|")
        category = parts[1]
        name = parts[2]
        function = parts[3]
        purpose = parts[4]
        account = parts[5]
        which_case = parts[6]
        status = parts[7]
        note = "|".join(parts[8:])   # just in case the note had a | in it

        key = (category, name)
        if key not in test_lookup:
            test_lookup[key] = {
                "category": category,
                "name": name,
                "function": function,
                "purpose": purpose,
                "results": {},
            }
            tests.append(test_lookup[key])
        test_lookup[key]["results"][(account, which_case)] = (status, note)

if len(tests) == 0:
    print("No results found in " + results_file + ". Run 'make test' first.")
    sys.exit(1)

# count everything up
total = 0
passed = 0
for t in tests:
    for status, note in t["results"].values():
        total += 1
        if status == "PASS":
            passed += 1
failed = total - passed

# ---------------------------------------------------------------------------
# Step 2: set up the text styles
# ---------------------------------------------------------------------------
styles = getSampleStyleSheet()
title_style = ParagraphStyle("title", parent=styles["Title"], textColor=DARK, fontSize=22, spaceAfter=4)
subtitle_style = ParagraphStyle("subtitle", parent=styles["Normal"], textColor=colors.HexColor("#5a6478"),
                                fontSize=10, alignment=1, spaceAfter=14)
heading_style = ParagraphStyle("heading", parent=styles["Heading2"], textColor=DARK, spaceBefore=10, spaceAfter=6)
body_style = ParagraphStyle("body", parent=styles["Normal"], fontSize=9.5, leading=13)
cell_style = ParagraphStyle("cell", parent=styles["Normal"], fontSize=8.5, leading=11)
cell_bold = ParagraphStyle("cellbold", parent=cell_style, fontName="Helvetica-Bold")
cell_code = ParagraphStyle("cellcode", parent=cell_style, fontName="Courier", fontSize=8)
header_style = ParagraphStyle("header", parent=cell_style, fontName="Helvetica-Bold", textColor=colors.white)
category_style = ParagraphStyle("category", parent=cell_style, fontName="Helvetica-Bold", fontSize=10, textColor=DARK)


def safe(text):
    # reportlab Paragraphs use little HTML tags, so we have to escape < > &
    return text.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")


def result_text(status):
    if status == "PASS":
        return "Met"
    if status == "FAIL":
        return "Not met"
    return "Not run"


def result_colours(status):
    if status == "PASS":
        return GREEN, GREEN_TEXT
    return RED, RED_TEXT


story = []

# ---------------------------------------------------------------------------
# Step 3: title and summary
# ---------------------------------------------------------------------------
story.append(Paragraph("Front End Test Report", title_style))
story.append(Paragraph("Game Distribution System &nbsp;&middot;&nbsp; Buy, Sell, Transaction List and Display Accounts"
                       " &nbsp;&middot;&nbsp; generated " + date.today().strftime("%B %d, %Y"), subtitle_style))

summary_data = [
    [Paragraph("Tests run", header_style), Paragraph("Cases run", header_style),
     Paragraph("Met expected output", header_style), Paragraph("Did not meet expected output", header_style),
     Paragraph("Pass rate", header_style)],
    [str(len(tests)), str(total), str(passed), str(failed), "%.1f%%" % (100.0 * passed / total)],
]
summary = Table(summary_data, colWidths=[1.6 * inch, 1.6 * inch, 2.0 * inch, 2.4 * inch, 1.4 * inch])
summary.setStyle(TableStyle([
    ("BACKGROUND", (0, 0), (-1, 0), DARK),
    ("ALIGN", (0, 1), (-1, 1), "CENTER"),
    ("FONTNAME", (0, 1), (-1, 1), "Helvetica-Bold"),
    ("FONTSIZE", (0, 1), (-1, 1), 16),
    ("TOPPADDING", (0, 1), (-1, 1), 8),
    ("BOTTOMPADDING", (0, 1), (-1, 1), 10),
    ("TEXTCOLOR", (2, 1), (2, 1), GREEN_TEXT),
    ("TEXTCOLOR", (3, 1), (3, 1), RED_TEXT if failed > 0 else GREEN_TEXT),
    ("BOX", (0, 0), (-1, -1), 0.8, GREY_LINE),
    ("INNERGRID", (0, 0), (-1, -1), 0.4, GREY_LINE),
    ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
]))
story.append(summary)
story.append(Spacer(1, 12))

story.append(Paragraph(
    "<b>How the tests work:</b> every test is a small C++ program in its own folder under <font face='Courier'>"
    "front_end/tests</font>. For each account type it runs one <i>success</i> case and one <i>failure</i> case. "
    "A case feeds <font face='Courier'>input.txt</font> into the front end, which calls the real functions in "
    "<font face='Courier'>functions.h</font>. The test then compares what was printed (<font face='Courier'>output.txt"
    "</font>) and the daily transaction file it wrote with the files in <font face='Courier'>expected_output/</font>. "
    "<b>Met</b> means both files matched exactly.", body_style))
story.append(Spacer(1, 8))

# a small table with how each category did
story.append(Paragraph("Results by category", heading_style))
category_rows = [[Paragraph(h, header_style) for h in ["Category", "Tests", "Cases", "Met", "Not met"]]]
categories = []
for t in tests:
    if t["category"] not in categories:
        categories.append(t["category"])
for c in categories:
    c_tests = [t for t in tests if t["category"] == c]
    c_total = sum(len(t["results"]) for t in c_tests)
    c_pass = sum(1 for t in c_tests for s, n in t["results"].values() if s == "PASS")
    category_rows.append([c, str(len(c_tests)), str(c_total), str(c_pass), str(c_total - c_pass)])
category_table = Table(category_rows, colWidths=[2.4 * inch, 1.1 * inch, 1.1 * inch, 1.1 * inch, 1.1 * inch])
category_style_list = [
    ("BACKGROUND", (0, 0), (-1, 0), DARK),
    ("ALIGN", (1, 1), (-1, -1), "CENTER"),
    ("FONTSIZE", (0, 1), (-1, -1), 9.5),
    ("BOX", (0, 0), (-1, -1), 0.8, GREY_LINE),
    ("INNERGRID", (0, 0), (-1, -1), 0.4, GREY_LINE),
    ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
]
for row in range(1, len(category_rows)):
    if row % 2 == 0:
        category_style_list.append(("BACKGROUND", (0, row), (-1, row), LIGHT))
    if category_rows[row][4] != "0":
        category_style_list.append(("TEXTCOLOR", (4, row), (4, row), RED_TEXT))
        category_style_list.append(("FONTNAME", (4, row), (4, row), "Helvetica-Bold"))
category_table.setStyle(TableStyle(category_style_list))
story.append(category_table)

# ---------------------------------------------------------------------------
# Step 4: the big table with every test, account type, success and failure
# ---------------------------------------------------------------------------
story.append(PageBreak())
story.append(Paragraph("Every test that ran", heading_style))

headers = ["Test ran", "Function tested", "Purpose", "Account type", "Success case", "Failure case"]
rows = [[Paragraph(h, header_style) for h in headers]]
style_list = [
    ("BACKGROUND", (0, 0), (-1, 0), DARK),
    ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
    ("BOX", (0, 0), (-1, -1), 0.8, GREY_LINE),
    ("INNERGRID", (0, 0), (-1, -1), 0.4, GREY_LINE),
    ("ALIGN", (4, 1), (5, -1), "CENTER"),
    ("FONTSIZE", (3, 1), (5, -1), 8.5),
    ("TOPPADDING", (0, 0), (-1, -1), 4),
    ("BOTTOMPADDING", (0, 0), (-1, -1), 4),
]

for c in categories:
    # a row that just says the category name, across the whole table
    row = len(rows)
    rows.append([Paragraph(safe(c), category_style), "", "", "", "", ""])
    style_list.append(("SPAN", (0, row), (-1, row)))
    style_list.append(("BACKGROUND", (0, row), (-1, row), LIGHT))

    for t in tests:
        if t["category"] != c:
            continue
        first_row = len(rows)
        for i in range(len(ACCOUNT_TYPES)):
            account = ACCOUNT_TYPES[i]
            success_status = t["results"].get((account, "success"), ("MISSING", ""))[0]
            failure_status = t["results"].get((account, "failure"), ("MISSING", ""))[0]
            if i == 0:
                first_cells = [Paragraph(safe(t["name"]) + "()", cell_code),
                               Paragraph(safe(t["function"]), cell_code),
                               Paragraph(safe(t["purpose"]), cell_style)]
            else:
                first_cells = ["", "", ""]   # these get covered by the SPAN below
            row = len(rows)
            rows.append(first_cells + [ACCOUNT_NAMES[account], result_text(success_status), result_text(failure_status)])

            # colour the result boxes green or red
            for col, status in ((4, success_status), (5, failure_status)):
                background, text_colour = result_colours(status)
                style_list.append(("BACKGROUND", (col, row), (col, row), background))
                style_list.append(("TEXTCOLOR", (col, row), (col, row), text_colour))
                style_list.append(("FONTNAME", (col, row), (col, row), "Helvetica-Bold"))

        # make the test name, function and purpose cover all 4 account rows
        last_row = len(rows) - 1
        for col in range(3):
            style_list.append(("SPAN", (col, first_row), (col, last_row)))
        style_list.append(("LINEBELOW", (0, last_row), (-1, last_row), 1.0, colors.HexColor("#8a93a8")))

big_table = Table(rows, colWidths=[1.85 * inch, 1.75 * inch, 2.9 * inch, 1.3 * inch, 0.95 * inch, 0.95 * inch],
                  repeatRows=1)
big_table.setStyle(TableStyle(style_list))
story.append(big_table)

# ---------------------------------------------------------------------------
# Step 5: list every case that did not match, and why
# ---------------------------------------------------------------------------
story.append(Spacer(1, 14))
story.append(Paragraph("Cases that did not meet the expected output", heading_style))

fail_rows = [[Paragraph(h, header_style) for h in ["Test", "Account / case", "First difference found"]]]
for t in tests:
    for account in ACCOUNT_TYPES:
        for which_case in ["success", "failure"]:
            status, note = t["results"].get((account, which_case), ("MISSING", "this case did not run"))
            if status != "PASS":
                fail_rows.append([Paragraph(safe(t["category"] + " / " + t["name"]), cell_code),
                                  Paragraph(account + " / " + which_case, cell_style),
                                  Paragraph(safe(note), cell_style)])

if len(fail_rows) == 1:
    story.append(Paragraph("None. Every case matched its expected output.", body_style))
else:
    fail_table = Table(fail_rows, colWidths=[2.6 * inch, 1.5 * inch, 5.6 * inch], repeatRows=1)
    fail_style = [
        ("BACKGROUND", (0, 0), (-1, 0), DARK),
        ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
        ("BOX", (0, 0), (-1, -1), 0.8, GREY_LINE),
        ("INNERGRID", (0, 0), (-1, -1), 0.4, GREY_LINE),
    ]
    for row in range(1, len(fail_rows)):
        if row % 2 == 0:
            fail_style.append(("BACKGROUND", (0, row), (-1, row), LIGHT))
    fail_table.setStyle(TableStyle(fail_style))
    story.append(fail_table)
    story.append(Spacer(1, 8))
    story.append(Paragraph(
        "Note: \"is not written yet\" means the case also uses a transaction (create, delete, addcredit or refund) "
        "that has not been written in <font face='Courier'>functions.h</font> yet, so the case can't fully match "
        "until that transaction is finished.", body_style))


# page numbers at the bottom of every page
def add_page_number(canvas, doc):
    canvas.saveState()
    canvas.setFont("Helvetica", 8)
    canvas.setFillColor(colors.HexColor("#5a6478"))
    canvas.drawRightString(landscape(letter)[0] - 0.5 * inch, 0.35 * inch, "Page %d" % doc.page)
    canvas.drawString(0.5 * inch, 0.35 * inch, "Front End Test Report")
    canvas.restoreState()


doc = SimpleDocTemplate(pdf_file, pagesize=landscape(letter), leftMargin=0.5 * inch, rightMargin=0.5 * inch,
                        topMargin=0.5 * inch, bottomMargin=0.6 * inch,
                        title="Front End Test Report", author="SQA Project")
doc.build(story, onFirstPage=add_page_number, onLaterPages=add_page_number)
print("Made " + pdf_file + " (" + str(passed) + " of " + str(total) + " cases met the expected output)")
