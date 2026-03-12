# CRT-Scan V1 Plan

## Purpose

Build a reliable baseline SKSE/CommonLibSSE NG-friendly plugin scaffold for Skyrim AE 1.6.1170 that can grow into a statistical CPU usage profiler for SKSE plugins.

## Core Idea

At a fixed interval, sample instruction pointers from selected Skyrim process threads, map sampled addresses to loaded modules, then aggregate counts into a report that highlights where CPU time is likely spent.

## V1 Goals

- Provide a clean C++20 project scaffold for Windows and Visual Studio with CMake
- Define core data types and component boundaries
- Implement simple and honest aggregation/report writing
- Leave integration-sensitive areas as clearly documented TODOs
- Keep design conservative and easy to extend

## Non-Goals

- Full SKSE plugin initialization wiring
- Production-grade thread suspension and context capture
- Complete module and thread enumeration implementation
- Real-time UI or in-game menu
- Advanced attribution heuristics and symbol resolution

## Architecture

- `PluginMain`: orchestration shell and eventual SKSE/CommonLib entry integration
- `ProfilerConfig`: configuration model and INI loading entry point
- `ModuleRegistry`: module snapshot and address-to-module lookup
- `ThreadRegistry`: thread snapshot and sampling target filtering
- `ThreadSampler`: sampling flow for instruction pointer capture
- `SampleAggregator`: accumulation and summary construction
- `CaptureSession`: timed capture loop control and lifecycle
- `ReportWriter`: text and JSON report generation

## Implementation Order

1. Plugin scaffold
2. ModuleRegistry
3. ThreadRegistry
4. ThreadSampler
5. SampleAggregator
6. CaptureSession
7. ReportWriter
8. In-game testing

## Future Versions

- Wire full CommonLibSSE NG plugin entry and lifecycle
- Implement Win32 module and thread enumeration
- Add robust sampling safeguards and timeout handling
- Improve module classification and grouping
- Add richer JSON schema and report metadata
- Add optional symbolization and stack sampling experiments
