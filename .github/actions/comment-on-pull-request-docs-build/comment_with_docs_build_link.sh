#!/bin/bash
set -euo pipefail

echo "Preparing to comment on PR-${PULL_REQUEST_ID} for project ${PROJECT_NAME}..."

GITHUB_API_URL="${GITHUB_API_URL:-https://github.boschdevcloud.com/api/v3}"

# Create comment body with unique identifier for this project
COMMENT_IDENTIFIER="<!-- docs-comment-${PROJECT_NAME} -->"
COMMENT_BODY="📚 Documentation of **${PROJECT_NAME}** for this pull request: ${DOCS_URL}"
FULL_COMMENT="${COMMENT_IDENTIFIER}
${COMMENT_BODY}"

echo "Getting all comments for PR-${PULL_REQUEST_ID}..."
COMMENTS_HTTP_RESPONSE=$(curl -sS -w "\n%{http_code}" \
  -H "Accept: application/vnd.github+json" \
  -H "Authorization: Bearer $GITHUB_TOKEN" \
  "${GITHUB_API_URL}/repos/${GITHUB_REPOSITORY}/issues/${PULL_REQUEST_ID}/comments")

COMMENTS_HTTP_STATUS=$(echo "$COMMENTS_HTTP_RESPONSE" | tail -n 1)
COMMENTS_RESPONSE=$(echo "$COMMENTS_HTTP_RESPONSE" | sed '$d')

if [ "$COMMENTS_HTTP_STATUS" -lt 200 ] || [ "$COMMENTS_HTTP_STATUS" -ge 300 ]; then
  echo "Failed to fetch PR comments (HTTP ${COMMENTS_HTTP_STATUS})"
  echo "Response: $COMMENTS_RESPONSE"
  exit 1
fi

if ! echo "$COMMENTS_RESPONSE" | jq -e 'type == "array"' >/dev/null 2>&1; then
  echo "Unexpected comments response format from GitHub API"
  echo "Response: $COMMENTS_RESPONSE"
  exit 1
fi

# Find existing comment for this specific project
EXISTING_COMMENT_ID=$(echo "$COMMENTS_RESPONSE" | jq -r ".[] | objects | select((.body? // \"\") | contains(\"${COMMENT_IDENTIFIER}\")) | .id" | head -n 1)

if [ -n "$EXISTING_COMMENT_ID" ]; then
  echo "Updating existing comment (ID: $EXISTING_COMMENT_ID) for ${PROJECT_NAME}..."
  curl -s -X PATCH \
    -H "Accept: application/vnd.github+json" \
    -H "Authorization: Bearer $GITHUB_TOKEN" \
    "${GITHUB_API_URL}/repos/${GITHUB_REPOSITORY}/issues/comments/${EXISTING_COMMENT_ID}" \
    -d "{\"body\":$(echo "$FULL_COMMENT" | jq -Rs .)}"
  echo "✓ Updated comment for ${PROJECT_NAME}"
else
  echo "Creating new comment for ${PROJECT_NAME}..."
  curl -s -X POST \
    -H "Accept: application/vnd.github+json" \
    -H "Authorization: Bearer $GITHUB_TOKEN" \
    "${GITHUB_API_URL}/repos/${GITHUB_REPOSITORY}/issues/${PULL_REQUEST_ID}/comments" \
    -d "{\"body\":$(echo "$FULL_COMMENT" | jq -Rs .)}"
  echo "✓ Posted new comment for ${PROJECT_NAME}"
fi
