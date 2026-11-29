DESKTOP GGUF MODELS
===================

Place the three desktop model files in this folder:

- Intelligent.gguf — Meta Llama 3.1 8B Instruct Q4_K_M weights
- Balanced.gguf — Gemma 3 4B IT Q4_K_M weights
- Speed.gguf — SmolLM2 1.7B Instruct Q4_K_M weights

Use Download-Desktop-Model.ps1 from the installation root to download one
mode or all three. The script writes only inside this Models folder.

The local filenames are intentionally concise. Renaming the files does not
change the model weights or their upstream architecture. The USB edition uses
its own independent model file and is not affected by these desktop names.
