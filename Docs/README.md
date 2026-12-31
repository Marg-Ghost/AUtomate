# PipeGuard: Überblick

## Ziel
Ein CLI-Tool, das in einem Repo Sicherheitslücken und fehlende Automatisierung findet.

## Ablauf

```mermaid
flowchart TD
    A[Repo] --> B[Scan-Engine]
    B --> C[Security-Checks]
    B --> D[Automation-Checks]
    C --> E[Einheitliche Findings-Liste]
    D --> E
    E --> F[Ausgabe: Text, später Terminal-UI]
    F --> G{KI-Erklärung gewünscht?}
    G -- ja --> H[Secrets entfernen, dann KI fragen]
    G -- nein --> I[Fertig]
    H --> I
```

## Features
- **Dynamische Analyse**: Scan von Repositories auf Sicherheitslücken (SQLi, XSS, API Keys).
- **Narrow Field**: Interaktive Methode zum Ausschließen spezifischer Verzeichnisse oder Dateien aus dem Scan-Bereich direkt vom User.
- **Automatisierung**: Identifizierung von fehlenden Automatisierungsstufen.

## Offene Entscheidungen
1. Welche Automation-Checks kommen in die erste Demo?
2. Nur GitHub Actions? (Vorschlag: ja)

## Nächste Dokumente
- 02-security-checks.md
- 03-automation-checks.md
- 04-cli-oberflaeche.md