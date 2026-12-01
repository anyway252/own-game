
# ADR-001: Use a Static Library for Engine

## Status

Accepted

## Context

The project separates the reusable Engine
functionality from the Game application.

We need to choose a library type for Engine.

The two main options are:

- Static Library
- Shared Library

## Decision

Use a Static Library for Engine during the
initial development stages.

## Reasons

- Simpler build and linking configuration.
- No initial need for DLL export/import management.
- Suitable for the current single-application project.
- Allows us to focus on engine architecture.

## Consequences

Positive:

- Simpler development workflow.
- Straightforward integration with Game.

Trade-offs:

- Engine code is linked into the executable.
- Independent runtime replacement of Engine
  is not available.

## Future Considerations

The library type can be reconsidered if the
project requires plugins, dynamic loading or
independent engine distribution.
