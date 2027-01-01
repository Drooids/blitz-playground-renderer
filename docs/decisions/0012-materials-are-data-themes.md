# D-0012 Materials are data; themes change the look
Status: Accepted
Date: 2027-01-02

## Context
The same assets should look retro, bright or oppressive, and rendering should grow toward realism.

## Decision
Materials describe surfaces and name no shader. A theme chooses lighting, fog and post effects and may override
materials. Lighting is linear, output goes through an offscreen HDR buffer, lights are scene data.

## Alternatives
A shader per asset: every new look would mean editing every asset.

## Consequences
Old looks stay selectable. A theme cannot invent surface detail: rust or decay needs other textures.
