# Feature 1: Offene API-Keys (C++17)

## Architektur

```mermaid
flowchart TD
    A[main: Befehl Sec] --> B[Reader.cpp: Queue mit Dateipfaden]
    C[api_keywords.txt] --> D[PrefixTree]
    B --> E[OpenApiKey.cpp: Datei für Datei, Zeile für Zeile]
    D --> E
    E --> F["std::vector&lt;Finding&gt;: file, line, keyword"]
    F --> G[main: Fehlerliste]
```

## Status
Erste Version implementiert. Funde werden pro Zeile gespeichert (erstes Keyword je Zeile).

## Noch prüfen
- [ ] Fake-Key wird gefunden, saubere Datei nicht
- [ ] Zwei Funde in einer Datei erscheinen beide
- [ ] Fehlende Keyword-Datei führt zu einer Fehlermeldung
- [ ] Key-Werte werden nie ausgegeben

## Bekannte Grenzen und nächste Verbesserungen
- Keywords wie `api` und `key` erzeugen Fehlalarme: zusätzlich einen zugewiesenen String verlangen
- .git, node_modules und Build-Ordner überspringen
- Git-Historie wird nicht geprüft
 