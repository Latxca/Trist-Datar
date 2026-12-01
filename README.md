# Trist Datar

A Windows 11-inspired interface concept by Aaron Sumler for a review-first data-destruction workflow.

## Safety boundary

This implementation is intentionally a **non-destructive simulator**. It does not access the filesystem, accept arbitrary paths, delete files, overwrite sectors, or claim that data is unrecoverable. All records are hard-coded in browser memory and the progress action only animates a simulated zero-fill verification.

An actual enterprise data-destruction product would need a separately reviewed native implementation, explicit authorization controls, audit logging, hardware-aware erasure verification, and legal/compliance review. Those capabilities are intentionally not included here.

## Run

Open `index.html` in a browser. No dependencies or build step are required.
