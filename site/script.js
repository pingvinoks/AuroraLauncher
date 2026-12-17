// Repository URL is filled after the GitHub repo is created.
const AURORA_REPO_URL = "REPO_URL";

if (AURORA_REPO_URL !== "REPO_URL") {
  document.querySelectorAll('a[href="REPO_URL"]').forEach((link) => {
    link.href = AURORA_REPO_URL;
  });
}
