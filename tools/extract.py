# Extract source code listings from the thesis PDF (Volume 2).
#
# Usage:
#   python3 tools/extract.py compiler   ThesisAppendix.pdf Compiler
#       Appendix G: the 24 files of the Aquarius compiler.
#   python3 tools/extract.py benchmarks ThesisAppendix.pdf Benchmarks
#       Appendix F: the C and Prolog benchmarks, as NAME.c and NAME.pl.
# Needs pdftotext (poppler-utils) on PATH.
#
# The listings are set in 10pt Courier (6pt per column) with a left margin
# of 78pt, so each word's column is round((xMin-78)/6).  Page numbers
# (9pt Times), appendix titles (10.8pt) and file titles (9.43pt) are
# dropped; in Appendix G a file title starts a new file.  Blank lines are
# recovered from the 12pt line pitch, also across page breaks.  The only
# character changes are the typesetter's glyphs back to ASCII: right
# quote -> ', circumflex -> ^, tilde -> ~, left quote -> `.
import re, html, sys, os, subprocess

CH={'’':"'", 'ˆ':'^', '˜':'~', '‘':'`'}
CODE_H=7.86     # height of a Courier word box
TITLE_H=9.43    # height of an Appendix G file title

def pdf_pages(pdf, first, last):
    t=subprocess.run(['pdftotext','-f',str(first),'-l',str(last),'-bbox',pdf,'-'],
                     check=True, capture_output=True, text=True).stdout
    return t.split('<page ')[1:]

def listing(pages, start=None):
    """Rebuild the text of the pages.  Returns [(name, [lines])]: one entry
    per file title found, or a single entry named start if given."""
    files=[]
    cur=None
    if start is not None:
        cur=(start,[]); files.append(cur)
    cur_bottom=0
    for p in pages:
        words=[]
        for m in re.finditer(r'xMin="([\d.]+)" yMin="([\d.]+)" xMax="([\d.]+)" yMax="([\d.]+)">([^<]*)<',p):
            x,y,X,Y=map(float,m.groups()[:4]); w=html.unescape(m[5])
            h=round(Y-y,2)
            if h==TITLE_H and start is None:
                cur=(w,[]); files.append(cur); continue
            if h!=CODE_H: continue   # page numbers and titles
            words.append((y,x,w))
        words.sort()
        lines=[]
        for y,x,w in words:
            if lines and abs(lines[-1][0]-y)<1: lines[-1][1].append((x,w))
            else: lines.append([y,[(x,w)]])
        body=cur[1]
        if not lines: continue
        # blank lines carried over the page break
        top=round((lines[0][0]-77.71)/12)
        is_title=abs(lines[0][0]-117.21)<1 and body==[]
        if not is_title and body:
            nb=max(top, cur_bottom)
            body.extend(['']*nb)
        prev=None
        for y,ws in lines:
            if prev is not None:
                body.extend(['']*(round((y-prev)/12)-1))
            prev=y
            s=''
            for x,w in sorted(ws):
                col=round((x-78)/6)
                if s and col<len(s)+1: col=len(s)+1
                s=s.ljust(col)+w
            for a,b in CH.items(): s=s.replace(a,b)
            body.append(s.rstrip())
        cur_bottom=max(0,round((713.71-prev)/12))
    return files

def trim(body):
    while body and body[0]=='': body.pop(0)
    while body and body[-1]=='': body.pop()
    return body

def compiler(pdf):
    # Appendix G occupies PDF pages 60-317.
    return listing(pdf_pages(pdf, 60, 317))

def semantics(pdf):
    # Appendix C, printed pp. 189-207 (208 is blank).
    return listing(pdf_pages(pdf, 17, 35), start='appendix_c.pl')

def benchmarks(pdf):
    # Appendix F occupies PDF pages 55-58.  Each benchmark sits between
    # lines of '%' characters; its C and Prolog versions are separated by
    # a line of '-' characters.  The separator lines are not part of either
    # program.  The name comes from the leading comment
    # "/* C version of NAME benchmark */".
    [(_, lines)]=listing(pdf_pages(pdf, 55, 58), start='appendix_f')
    sections=[[]]
    for l in lines:
        if re.fullmatch(r'%{20,}', l): sections.append([])
        else: sections[-1].append(l)
    files=[]
    for sec in sections:
        if not any(sec): continue
        dash=[i for i,l in enumerate(sec) if re.fullmatch(r'-{20,}', l)]
        assert len(dash)==1, sec[:3]
        c, pl = trim(sec[:dash[0]]), trim(sec[dash[0]+1:])
        name=re.fullmatch(r'/\* C version of (\w+) benchmark \*/', c[0])[1]
        assert pl[0]=='/* Prolog version of %s benchmark */' % name, pl[0]
        files += [(name+'.c', c), (name+'.pl', pl)]
    return files

def main():
    what, pdf, out = sys.argv[1:4]
    files={'compiler': compiler, 'benchmarks': benchmarks,
           'semantics': semantics}[what](pdf)
    os.makedirs(out, exist_ok=True)
    for name,body in files:
        trim(body)
        with open(os.path.join(out,name),'w') as f: f.write('\n'.join(body)+'\n')
        print(name,len(body))

if __name__=='__main__':
    main()
