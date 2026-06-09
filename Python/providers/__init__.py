"""LLM provider abstraction for the Unreal MCP chat host.

One canonical tool/message model + a :class:`Provider` ABC with three adapters
(Anthropic, OpenAI, Gemini). The orchestrator drives the multi-turn agentic
loop; each provider performs a single streamed assistant turn.
"""
