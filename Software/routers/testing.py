"""Automatische tests starten via Swagger, voor ingelogde accounts."""

import subprocess
import sys
import threading

from fastapi import APIRouter, HTTPException
from pydantic import BaseModel

from responses import error_responses
from database import PROJECT_DIR
from dependencies import CurrentUser

router = APIRouter()
test_lock = threading.Lock()


class TestResult(BaseModel):
    passed: bool
    exit_code: int
    output: str


@router.post("/tests/run", tags=["Tests"], response_model=TestResult, responses={**error_responses(401, 409), 504: {"description": "Tests duurden langer dan 2 minuten."}},
             summary="Alle automatische tests uitvoeren")
def run_tests(user: CurrentUser):
    """Klik op Execute en wacht op de uitslag (maximaal 2 minuten).

    De tests gebruiken tijdelijke databases. Elk ingelogd account mag dit starten.
    Een geslaagde testuitvoering vervangt de peer review niet.
    """
    if not test_lock.acquire(blocking=False):
        raise HTTPException(status_code=409, detail="Er loopt al een testuitvoering.")
    try:
        result = subprocess.run(
            [sys.executable, "-m", "pytest", "tests", "-q", "--color=no"],
            cwd=PROJECT_DIR, capture_output=True, text=True,
            encoding="utf-8", errors="replace", timeout=120,
        )
        return TestResult(passed=result.returncode == 0, exit_code=result.returncode,
                          output=result.stdout + result.stderr)
    except subprocess.TimeoutExpired:
        raise HTTPException(status_code=504, detail="Tests duurden langer dan 2 minuten.")
    finally:
        test_lock.release()
