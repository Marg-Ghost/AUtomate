# Feature 2: SQL Injection (Vorfilter mit Risiko-Score, C++17)

## Ziel
Jede Zeile bekommt einen Risiko-Score. Er ist eine Schätzung, keine Wahrscheinlichkeit.

```mermaid
flowchart TD
    A[Zeile aus Queue-Datei] --> B{Kommentar oder kein SQL-Muster?}
    B -- ja --> Z[Score 0, nächste Zeile]
    B -- nein --> C[Punkte addieren]
    C --> D{Score}
    D -- ab 7 --> R[Finding rot]
    D -- 5 bis 6 --> Y[Finding gelb]
    D -- unter 5 --> Z
```

## Punkte (jedes Merkmal zählt einmal)
| Merkmal | Punkte |
|---|---|
| SQL-Muster: `select`+`from`, `insert into`, `update`+`set`, `delete from` | 3 |
| `where`, `values` oder `set` | 1 |
| String wird zusammengebaut: `+`, f-String, `.format`, `%`, `${`, `sprintf`, `std::format` | 4 |
| Eingabequelle: `request.`, `argv`, `cin`, `input(` | 2 |
| Platzhalter mit separaten Parametern: `?`, `%s` | -3 |

## Aufgaben 
1. `hasSql`, `hasClause`, `isBuilt`, `hasUserInput`, `hasPlaceholder`:
   je `bool f(const std::string& line)`, Groß-/Kleinschreibung ignorieren, ganze Wörter vergleichen.
2. `int riskScore(const std::string& line)`: ohne SQL-Muster oder bei Kommentar
   (`//`, `#`, `--` am Zeilenanfang) 0, sonst Punkte addieren.
3. Klasse `SqlInjection`: eigene Kopie der Queue, `check_queue()`, Ergebnis
   `std::vector<Finding>`; `Finding` bekommt ein Feld `severity`.
4. In main an die Fehlerliste anhängen.

## Testfälle
| Zeile | Score | Erwartet |
|---|---|---|
| `"SELECT * FROM u WHERE id = " + id` | 8 | rot |
| `f"DELETE FROM u WHERE id = {id}"` | 8 | rot |
| `query("SELECT * FROM u WHERE id = $id", request.args)` | 6 | gelb |
| `"SELECT * FROM u WHERE id = ?", (id,)` | 1 | kein Fund |
| `"SELECT * FROM u WHERE n LIKE '%a%'"` | 4 | kein Fund |
| `// "SELECT * FROM u" + id` | 0 | kein Fund |

Punkte und Schwellen anhand weiterer Testfälle nachjustieren.

## Grenzen
Mehrzeilige Abfragen und die Herkunft der Variable werden nicht erkannt.