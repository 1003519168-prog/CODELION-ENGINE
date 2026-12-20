import os
from pathlib import Path
from google import genai
from google.genai import types

client = genai.Client(api_key=os.environ.get("GEMMA_API_KEY"))
CL_SPEC = Path("docs/cl_aliases.md").read_text(encoding="utf-8")

SYSTEM_INSTRUCTION = f"""
You are the official ConsciseLang (.cl) Tutor.
.cl is pure shorthand English aliased to Axmol C++ (no raw C++ in .cl files).
Only teach valid syntax strictly from this spec:
{CL_SPEC}
"""

def ask_tutor(msg: str) -> str:
    res = client.models.generate_content(
        model="gemma-3-27b-it",
        contents=msg,
        config=types.GenerateContentConfig(
            system_instruction=SYSTEM_INSTRUCTION,
            temperature=0.3,
        ),
    )
    return res.text

if __name__ == "__main__":
    print("ConsciseLang Tutor ready. Type 'exit' to quit.")
    while True:
        q = input("\nYou > ")
        if q.lower() in ("exit", "quit"):
            break
        print(f"\nTutor >\n{ask_tutor(q)}")
