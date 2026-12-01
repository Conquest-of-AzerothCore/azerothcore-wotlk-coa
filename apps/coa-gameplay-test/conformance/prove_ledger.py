from pathlib import Path
from typing import Callable, Mapping, Sequence

from coverage import (BEHAVIOUR, CLAIM_WORDS, DATA, DECLARED_CLAIMS, PROMISE_OF, claim_rows, clause_claims,
                      clause_coverage, load_clauses, require_claims, require_promise_sources, resolved_labels)
from profile import require_server_sha
from prove import RunOutcome


def manifest_labels(manifest: dict) -> dict[str, str]:
    return {expectation['label']: '' for entry in manifest['scenarios']
            for expectation in entry.get('expectations', [])}


def running_labels(labels: list[str], present: dict[str, str]) -> list[str] | None:
    matched = [resolved_labels(label, present) for label in labels]
    if not labels or not all(matched):
        return None
    return [match for matches in matched for match in matches]


def clause_rows(clause: dict, present: dict[str, str]) -> list[dict]:
    if DECLARED_CLAIMS not in clause:
        labels = running_labels(clause.get('labels') or [], present)
        return [] if labels is None else [{**clause, 'labels': labels}]
    claims = [(claim, running_labels(claim['labels'], present)) for claim in clause_claims(clause)]
    if all(labels is not None for _, labels in claims):
        return [{**clause, DECLARED_CLAIMS: [{**claim, 'labels': labels} for claim, labels in claims]}]
    base = {key: value for key, value in clause.items() if key != DECLARED_CLAIMS}
    return [{**base, CLAIM_WORDS: claim[CLAIM_WORDS], 'labels': labels} for claim, labels in claims
            if labels is not None]


def ledger_rows(ledger: Sequence[dict]) -> Callable[[dict], list[dict]]:
    require_claims(list(ledger))
    require_promise_sources(list(ledger))

    def rows(manifest: dict) -> list[dict]:
        present = manifest_labels(manifest)
        return [row for clause in ledger if clause.get('kind') == 'claim' for row in clause_rows(clause, present)]
    return rows


def promise_sources(rows: list[dict]) -> list[dict]:
    present = {(row['spell'], row['clause']) for row in rows}
    named = dict.fromkeys((row['spell'], row[PROMISE_OF]) for row in rows if PROMISE_OF in row)
    return [{'spell': spell, 'clause': text, 'labels': [], 'kind': 'no_claim'} for spell, text in named
            if (spell, text) not in present]


def with_promise(row: dict, found: list[dict]) -> list[dict]:
    return [{**entry, PROMISE_OF: row[PROMISE_OF]} for entry in found] if PROMISE_OF in row else found


def ledger_evidence(rows: list[dict], outcomes: Sequence[RunOutcome]) -> list[dict]:
    judged = promise_sources(rows) + rows
    results = [clause_coverage(judged, outcome.verdicts, outcome.header.get('build')) for outcome in outcomes]
    sha = [require_server_sha(outcome.header.get('spell_dbc_sha256'), f'verdicts of {outcome.header.get("results")}')
           for outcome in outcomes][0]
    kept = []
    for index, row in enumerate(rows):
        per_run = [result.claim_evidence[index] for result in results]
        statuses = [BEHAVIOUR if {run[claim] for run in per_run} == {BEHAVIOUR} else DATA
                    for claim in range(len(per_run[0]))]
        kept += with_promise(row, claim_rows(row, statuses, sha))
    return kept


def coverage_figures(ledger: Sequence[dict], outcome: RunOutcome) -> dict:
    result = clause_coverage(list(ledger), outcome.verdicts, outcome.header.get('build'))
    return {'proven': result.proven, 'behaviour': result.behaviour, 'data': result.data, 'total': result.total,
            'not_measured': len(result.not_measured), 'tool_gaps_accepted': result.accepted_tool_gaps,
            'tool_gaps_pending': result.pending_tool_gaps, 'resolved': result.resolved}


def ledger_coverage(ledger: Sequence[dict]) -> Callable[[Sequence[RunOutcome]], Mapping]:
    def annotate(outcomes: Sequence[RunOutcome]) -> Mapping:
        return {'coverage': [coverage_figures(ledger, outcome) for outcome in outcomes]}
    return annotate


def ledger_hooks(path: Path):
    ledger = load_clauses(path)
    return ledger_rows(ledger), ledger_evidence, ledger_coverage(ledger)
