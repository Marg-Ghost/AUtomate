# Feature 2: SQL Injection (Vorfilter, C++17)

## Ziel
Zeilen markieren, in denen SQL mit Variablen zusammengebaut wird. Gelb = bitte prüfen.

```mermaid
flowchart TD
    A[Queue aus Reader.cpp] --> B[Zeile lesen]
    B --> C{Kommentarzeile?}
    C -- ja --> B
    C -- nein --> D{SQL-Muster?}
    D -- nein --> B
    D -- ja --> E{String wird zusammengebaut?}
    E -- nein --> B
    E -- ja --> F["Finding: file, line, keyword (gelb)"]
    F --> B
```

## Aufgaben für die lokale KI (einzeln geben, nach jeder testen)

### 1. `bool hasSql(const std::string& line)`
Ohne Beachtung der Groß-/Kleinschreibung: `select` + `from`, `insert into`,
`update` + `set`, `delete from`.

### 2. `bool isBuilt(const std::string& line)`
`+` neben einem String, f-String mit `{`, `.format(`, `%` mit Variable nach dem String,
`${`, `sprintf`, `std::format`.

### 3. Klasse `SqlInjection`
Wie `OpenApiKey`: eigene Kopie der Queue, `check_queue()`, Ergebnis als
`std::vector<Finding>`. Kommentarzeilen (`//`, `#`, `--`) überspringen.

### 4. In main einhängen
Funde an die Fehlerliste anhängen.

## Testfälle
| Zeile | Erwartet |
|---|---|
| `"SELECT * FROM u WHERE id = " + id` | Fund |
| `f"DELETE FROM u WHERE id = {id}"` | Fund |
| `"SELECT * FROM u WHERE id = ?", (id,)` | kein Fund |
| `"SELECT * FROM u WHERE n LIKE '%a%'"` | kein Fund |
| `// "SELECT * FROM u" + id` | kein Fund |

## Grenzen
Mehrzeilige Abfragen und die Herkunft der Variable werden nicht erkannt.