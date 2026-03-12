# CRT-Scan

CRT-Scan is a planned SKSE plugin for Skyrim AE 1.6.1170 that profiles CPU usage of loaded modules, with a focus on SKSE plugins. The profiler uses statistical sampling of thread instruction pointers and attributes samples to the module that owns each sampled address.

This repository currently contains a V1 scaffold. It sets up project structure, interfaces, and a conservative implementation baseline that is ready for incremental development.

## Planned Components

- Plugin bootstrap and orchestration layer
- Configuration loading (`ProfilerConfig`)
- Module discovery and lookup (`ModuleRegistry`)
- Thread discovery and filtering (`ThreadRegistry`)
- Thread sampling pipeline (`ThreadSampler`)
- Sample aggregation (`SampleAggregator`)
- Capture lifecycle management (`CaptureSession`)
- Report output (`ReportWriter`)

## Implementation Order

1. Plugin scaffold
2. ModuleRegistry
3. ThreadRegistry
4. ThreadSampler
5. SampleAggregator
6. CaptureSession
7. ReportWriter
8. In-game testing

## Status

- V1 scaffold in place
- Core classes and interfaces created
- Minimal honest implementations where appropriate
- TODO markers included for unimplemented SKSE and Win32 integration points
