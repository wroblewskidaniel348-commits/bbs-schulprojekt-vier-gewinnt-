# Automatische Funktionskontrolle. Python wird nur fuer Tests benoetigt.
import os
import pathlib
import subprocess
import tempfile

exe = pathlib.Path('VierGewinnt.exe' if os.name == 'nt' else 'VierGewinnt').resolve()

def run(text, folder):
    p = subprocess.run([str(exe)], input=text, text=True, capture_output=True,
                       cwd=folder, timeout=5, check=True)
    return p.stdout

with tempfile.TemporaryDirectory() as tmp:
    folder = pathlib.Path(tmp)
    save = folder / 'spielstand.txt'
    score = folder / 'highscore.txt'
    out = run('abc\n1\n2\n\nAnna\nAnna\nBen\n9\n2abc\n1\n1\n1\n1\n1\n1\n1\n2\n0\n0\n', tmp)
    assert out.count('Ungueltige Eingabe') == 3
    assert out.count('Bitte einen eindeutigen Namen') == 2
    assert 'Spalte ist voll' in out
    assert out.count('Anna [X] ist am Zug.') == 5
    assert out.count('Ben [O] ist am Zug.') == 4
    assert 'VIER GEWINNT' in run('', tmp)
    assert 'Spielstand nicht lesbar' in run('4\n0\n', tmp)
    assert 'Keine laufende Partie' in run('2\n3\n0\n', tmp)

    # Laden auch bei zwei und drei Spielern, inklusive leerer Partie.
    for count, names in [(2, ['Anna','Ben']), (3, ['Anna','Ben','Tom'])]:
        out = run('1\n'+str(count)+'\n'+'\n'.join(names)+'\n0\n3\n0\n', tmp)
        assert 'Spiel gespeichert.' in out
        out = run('4\n0\n0\n', tmp)
        assert 'Spiel geladen.' in out and 'Anna [X] ist am Zug.' in out
    # Drei und vier Spieler, Spalten 9, 10 und 11, Zugwechsel.
    out = run('1\n3\nAnna\nBen\nTom\n9\n8\n7\n0\n0\n', tmp)
    assert 'Spalte 1 bis 9' in out and 'Tom [A] ist am Zug.' in out
    out = run('1\n4\nAnna\nBen\nTom\nMia\n10\n11\n9\n8\n0\n3\n0\n', tmp)
    assert 'Spalte 1 bis 11' in out and 'Mia [B] ist am Zug.' in out
    assert 'Spiel gespeichert.' in out
    assert save.read_text().split()[-4:] == ['9', '10', '8', '7']
    # Neuer Prozess: Name, Steine, Groesse und naechster Spieler bleiben erhalten.
    out = run('4\n11\n0\n3\n0\n', tmp)
    assert 'Spiel geladen.' in out and 'Anna [X] ist am Zug.' in out
    assert 'Ben [O] ist am Zug.' in out and 'Spiel gespeichert.' in out
    assert save.read_text().split()[-5:] == ['9', '10', '8', '7', '10']
    out = run('4\n0\n2\n0\n1\n0\n2\n0\n0\n', tmp)
    assert out.count('Ben [O] ist am Zug.') == 3
    # Defekter Spielstand: bestehende Partie bleibt erhalten.
    for bad in ['VG2\n4 1\nAnna\nBen\nTom\nMia\n11\n',
                'VG2\n2 1\nAnna\nAnna\n0\n',
                'VG2\n2 7\nAnna\nBen\n0 6 1 6 2 6 3\n',
                'VG2\n2 0\nAnna\nBen\nextra\n',
                'VG2\n2 2\nAnna\nBen\n1\n',
                'VG2\n2 7\nAnna\nBen\n0 0 0 0 0 0 0\n']:
        save.write_text(bad)
        out = run('1\n2\nMax\nLisa\n1\n0\n4\n1\n2\n0\n0\n', tmp)
        assert 'Ungueltiger Spielstand' in out and out.count('Lisa [O] ist am Zug.') == 2
        assert save.read_text() == bad
    # Siege und dauerhafte Rangliste, Sortierung und erneutes Starten.
    for name in ['Anna', 'Ben', 'Anna']:
        out = run(f'1\n2\n{name}\nGegner\n1\n7\n2\n7\n3\n7\n4\n0\n', tmp)
        assert f'{name} gewinnt!' in out
    out = run('5\n0\n', tmp)
    assert '1. Anna: 2' in out and '2. Ben: 1' in out
    before = score.read_text()
    moves = [3, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 7, 5, 5, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7]
    out = run('1\n2\nAnna\nBen\n' + '\n'.join(map(str, moves)) + '\n0\n', tmp)
    assert 'Unentschieden.' in out and 'gewinnt!' not in out
    assert score.read_text() == before
    # Spieler 3 und Spieler 4 koennen ebenfalls gewinnen.
    for count, winner, turns in [(3, 'Tom', [7,8,1,7,8,2,7,8,3,6,6,4]),
                                 (4, 'Mia', [8,9,10,1,8,9,10,2,8,9,10,3,7,7,7,4])]:
        names = ['Anna','Ben','Tom','Mia'][:count]
        out = run('1\n'+str(count)+'\n'+'\n'.join(names)+'\n'+'\n'.join(map(str, turns))+'\n0\n', tmp)
        assert winner + ' gewinnt!' in out
    score.write_text('broken')
    out = run('5\n1\n2\nAnna\nBen\n1\n7\n2\n7\n3\n7\n4\n0\n', tmp)
    assert 'Highscore beschaedigt' in out and score.read_text() == 'broken'
print('Konsolentests bestanden (2-4 Spieler, Laden, Speichern, Highscore, Fehlerfaelle).')
