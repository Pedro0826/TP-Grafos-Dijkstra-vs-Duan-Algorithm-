import zipfile
import xml.etree.ElementTree as ET
from pathlib import Path
ns={'w':'http://schemas.openxmlformats.org/wordprocessingml/2006/main'}
files=['TrabalhosRelacionados_Topico4.docx','AbordagemEMetodologia_Topico5.docx','ResultadoEDiscussoes_Topico6.docx']
base=Path(__file__).resolve().parent
for f in files:
    p=base/f
    if not p.exists():
        print('MISSING',f)
        continue
    with zipfile.ZipFile(p) as z:
        data=z.read('word/document.xml')
    root=ET.fromstring(data)
    paras=[]
    for para in root.findall('.//w:p',ns):
        texts=[t.text for t in para.findall('.//w:t',ns) if t.text]
        if texts:
            paras.append(''.join(texts))
    out=base/(f.replace('.docx','.txt'))
    out.write_text('\n\n'.join(paras),encoding='utf-8')
    print('WROTE',out)
