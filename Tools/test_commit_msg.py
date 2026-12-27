"""Unit tests for .githooks/commit-msg."""
import importlib.machinery
import importlib.util
import io
import os
import sys
import unittest
from unittest import mock

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def load_hook():
    path = os.path.join(ROOT, ".githooks", "commit-msg")
    loader = importlib.machinery.SourceFileLoader("commit_msg", path)
    module = importlib.util.module_from_spec(
        importlib.util.spec_from_loader(loader.name, loader)
    )
    with mock.patch.object(sys, "dont_write_bytecode", True):
        loader.exec_module(module)
    return module


HOOK = load_hook()

ENV = {
    "GIT_AUTHOR_NAME": "mo",
    "GIT_AUTHOR_EMAIL": "me@itsmo.me",
    "GIT_COMMITTER_NAME": "mo",
    "GIT_COMMITTER_EMAIL": "me@itsmo.me",
}
VALID = "feat(decomp): match prop routine\n"


class CheckTest(unittest.TestCase):
    def assert_refused(self, message, reason, env=ENV):
        self.assertIn(reason, HOOK.check(message, env) or "")

    def test_accepts_valid_conventional_subject(self):
        self.assertIsNone(HOOK.check(VALID, ENV))

    def test_ignores_comments_and_everything_below_scissors(self):
        message = (
            "# Please enter the commit message\n"
            + VALID
            + "# Co-Authored-By: Claude\n"
            + HOOK.SCISSORS
            + "\nCo-Authored-By: Claude <noreply@anthropic.com>\n"
        )
        self.assertIsNone(HOOK.check(message, ENV))

    def test_blocks_empty_message(self):
        for message in ("", "\n \t\n", "# only a comment\n"):
            with self.subTest(message=message):
                self.assert_refused(message, "empty commit message")

    def test_blocks_non_conventional_subject(self):
        for subject in (
            "Match prop routine",
            "feat: match prop routine",
            "Feat(decomp): match prop routine",
            "feat(Decomp): match prop routine",
            "feat(decomp):match prop routine",
        ):
            with self.subTest(subject=subject):
                self.assert_refused(subject + "\n", "must match")

    def test_limits_subject_to_100(self):
        prefix = "feat(decomp): "
        self.assertIsNone(HOOK.check(prefix + "a" * (100 - len(prefix)), ENV))
        self.assert_refused(prefix + "a" * (101 - len(prefix)), "exceeds 100")

    def test_blocks_two_sentences_in_subject(self):
        self.assert_refused(
            "feat(decomp): match prop. Also update docs\n", "single short sentence"
        )

    def test_blocks_attribution_trailers(self):
        for trailer in (
            "Co-Authored-By",
            "co-committed-by",
            "Also-by",
            "Authored-by",
            "Generated-by",
            "Assisted-by",
            "  Claude-Session ",
        ):
            with self.subTest(trailer=trailer):
                self.assert_refused(
                    f"{VALID}\n{trailer}: Alice <alice@example.com>\n", "trailers"
                )

    def test_blocks_ai_credits(self):
        for credit in (
            "Claude",
            "Anthropic",
            "noreply@anthropic.com",
            "claude.ai",
            "Generated with a tool",
            "OpenAI",
            "ChatGPT",
            "Codex",
            "Copilot",
            "Gemini",
        ):
            with self.subTest(credit=credit):
                self.assert_refused(f"{VALID}\n{credit}\n", "AI credits")

    def test_blocks_bad_author_in_every_env_field(self):
        for name in ENV:
            for value in ("mo, bob", "mo; bob", "mo & bob", "Claude", "codex"):
                with self.subTest(name=name, value=value):
                    self.assert_refused(
                        VALID, "single human author", {**ENV, name: value}
                    )


class MainTest(unittest.TestCase):
    def run_main(self, argv, message=VALID, exists=True):
        opened = mock.mock_open(read_data=message)
        with mock.patch.object(HOOK.os.path, "isfile", return_value=exists), \
                mock.patch("builtins.open", opened), \
                mock.patch.object(HOOK.sys, "stderr", new_callable=io.StringIO) as err:
            return HOOK.main(argv, ENV), err.getvalue()

    def test_exits_zero_on_valid_message(self):
        self.assertEqual(self.run_main(["commit-msg", "MSG"]), (0, ""))

    def test_exits_one_and_reports_reason(self):
        code, err = self.run_main(["commit-msg", "MSG"], message="bad\n")
        self.assertEqual(code, 1)
        self.assertTrue(err.startswith("commit-msg: subject must match"), err)

    def test_requires_message_file(self):
        for argv, exists in ((["commit-msg"], True), (["commit-msg", "MSG"], False)):
            with self.subTest(argv=argv):
                code, err = self.run_main(argv, exists=exists)
                self.assertEqual(code, 1)
                self.assertIn("missing commit message file", err)


if __name__ == "__main__":
    unittest.main()
