# Gerador de ROM do GTA 2 64 para Windows. Os arquivos do GTA 2 de PC da pessoa entram, a ROM do N64 sai.
import zipfile
from romkit import *
import stage_data as sd
SAIDA = 'GTA 2 64.z64'
def pasta_do_jogo():
    def boa(p): return os.path.basename(p).lower() == sd.MARKER
    for p in arquivos(boa, fundo=5): return os.path.dirname(p)
    for p in arquivos(lambda p: p.lower().endswith('.zip'), fundo=1):
        d = do_zip(p)
        if d: return d
    pf = [os.environ.get(k, '') for k in ('ProgramFiles(x86)', 'ProgramFiles', 'SystemDrive')]
    for r in pf:
        for n in ('Rockstar Games/GTA2', 'Rockstar Games/GTA 2', 'GTA2', 'GTA 2', 'Games/GTA2', 'Take2/GTA2'):
            d = os.path.join(r + os.sep, n)
            if r and os.path.isdir(d):
                for p in arquivos(boa, d): return os.path.dirname(p)
    print('GTA 2 was not found in this folder. In the window that opened, pick the file "e.gxt" inside the "data" folder of your GTA 2.')
    p = janela('Pick data\\e.gxt of your GTA 2 (or a ZIP of the data folder)', 'e.gxt;gta2.exe;*.zip')
    if p.lower().endswith('.zip') and do_zip(p): return do_zip(p)
    if p:
        for q in arquivos(boa, os.path.dirname(p)): return os.path.dirname(q)
    raise Erro('Copy the "data" folder of your GTA 2 for PC next to BUILD ROM.bat and try again.\nIf you only have the installer, install the game first.')
def do_zip(p):
    try:
        with zipfile.ZipFile(p) as z:
            m = [i.filename for i in z.infolist() if i.filename.lower().rsplit('/', 1)[-1] == sd.MARKER]
            if not m: return ''
            d = os.path.join(W, 'zip'); base = m[0][:-len(sd.MARKER)]
            for i in z.infolist():
                if i.filename.startswith(base): z.extract(i, d)
            return os.path.join(d, *base.split('/'))
    except (zipfile.BadZipFile, RuntimeError, NotImplementedError): return ''
def faz():
    src = pasta_do_jogo(); nec = [e for e in sd.entries(sd.MAPS.split(), sd.BONUS.split(), sd.RADIOS.split(), True) if e not in ('s.gxt', 'p.gxt')]
    nec += ['audio/%s.%s' % (m, x) for m in ('ste', 'wil') for x in ('raw', 'sdt')]; falta = [e for e in nec if not sd.find_ci(src, e)]
    if falta: raise Erro('Your copy of GTA 2 is missing files:\n  ' + ', '.join(falta[:12]) + (' ...' if len(falta) > 12 else '') + '\nInstall the full game (with the music) and try again.')
    print('GTA 2 found: %s\n' % src)
    if not sd.find_ci(src, 'movie/intro.bik'): print('No movie\\intro.bik: the ROM will have no opening movie.\n')
    ff, ac = ferramenta('ffmpeg'), ferramenta('audioconv64'); radio, fila = sd.convert_radio, []
    sys.stdout = open(W + '/log2.txt', 'w', encoding='utf8')         # as mensagens do script vao para o log
    try:
        with ThreadPoolExecutor(CPUS) as ex, Etapa(1, 2, 'Maps, sounds, radios and movie', 180):
            sd.convert_radio = lambda *a: fila.append(ex.submit(radio, *a))     # as radios em paralelo
            anda = sd.walk_files; dados = os.path.join(W + '/fs', 'data')
            def espera(q):                                                      # antes da limpeza final, as radios tem de estar prontas
                if q == dados: [x.result() for x in fila]
                return anda(q)
            sd.walk_files = espera; sd.stage(src, W + '/fs', ac, ffmpeg=ff)
    except subprocess.CalledProcessError as e: raise Erro('One step of the conversion failed: %s (code %d)' % (os.path.basename(str(e.cmd[1] if 'python' in str(e.cmd[0]) else e.cmd[0])), e.returncode))
    finally: sys.stdout.close(); sys.stdout = sys.__stdout__
    with Etapa(2, 2, 'Building the ROM', 3): monta('gta2_recomp', SAIDA, 'GTA 2 N64', ['--controller1', 'n64,pak=controller', '--expansionpak', 'required'], 'N')
if __name__ == '__main__': principal('GTA 2', SAIDA, 1, faz, 'It needs the Expansion Pak. Saves go to the Controller Pak.')
