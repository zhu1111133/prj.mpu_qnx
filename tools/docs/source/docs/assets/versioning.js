/* Version selector support file... see also ../templates/layout.html */
function normalizeUrl(url) {
    return url.endsWith('/') ? url : url + '/';
}
function fileExists(version, version_url, html_element_id) {
    $.ajax({
        url: normalizeUrl(version_url),
        type: "HEAD",
        error: function () {
            const element = document.getElementById(html_element_id);
            element.addEventListener("click", function (e) {
                e.preventDefault()
            })
            element.classList.add("dead-link")
            element.title = "This page is not available in v" + version
        }
    });
}

function replaceLastCaseInsensitive(BaseUrl, originalString, searchValue, replaceValue) {
    // Check if the target is latest version
    if (replaceValue === 'latest') {
        return BaseUrl;
    }
    // Find the last occurrence of the search value
    const lastIndex = originalString.toLowerCase().lastIndexOf(searchValue.toLowerCase());

    // If the search value is not found, return the original string
    if (lastIndex === -1) {
        return originalString;
    }

    // Extract the portion before and after the last occurrence
    const prefix = originalString.slice(0, lastIndex);
    const suffix = originalString.slice(lastIndex + searchValue.length);

    // Build a new string replacing the last occurrence
    return prefix + replaceValue + suffix
}

function getVersionURL(BaseUrl, target, current_version) {
    return replaceLastCaseInsensitive(BaseUrl, document.URL, current_version, target)
}

function setVersionSelectorStyle() {
    var badgeStyleMinimumWidth = 768
    if ($(window).width() < badgeStyleMinimumWidth) {
        $("#rst-versions").removeClass('rst-badge')
    } else {
        $("#rst-versions").addClass('rst-badge')
    }
}

function populateVersionSelector(BaseUrl, current_version, versions, branches, pullrequests) {
    if ((branches !== undefined && branches.length != 0) || (versions !== undefined && versions.length != 0) || (pullrequests !== undefined && pullrequests.length != 0)) {
        $("#rst-versions").removeClass('hidden')
        $("#current-version-label").text(current_version)
        setVersionSelectorStyle()
        $("#rst-versions").append(`
            <div class="rst-other-versions">
                ${current_version != 'latest' ?
                `<dl id="latest-version">
                <dd><a href="${getVersionURL(BaseUrl, 'latest', current_version)}">Switch to latest version</a></dd>
                </dl>` : ''}
                <dl id="rst-branches" class="hidden">
                <dt>Branches</dt>
                </dl>
                <dl id="rst-other-versions" class="hidden">
                <dt>Previous Versions</dt>
                </dl>
            </div>
        `)
        branches.forEach(function (branch, index) {
            if (current_version != branch) {
                const branchUrl = getVersionURL(BaseUrl, branch, current_version)
                $("#rst-branches").removeClass("hidden")
                $("#rst-branches").append(`
                    <dd><a id="${branch}" href="${branchUrl}">${branch}</a></dd>
                `)
                fileExists(branch, branchUrl, branch)
            }
        })
        versions.forEach(versionItem => {
            const {name,version,url} = versionItem;
            if (current_version != version) {
                $("#rst-other-versions").removeClass("hidden")
                $("#rst-other-versions").append(`
                    <dd><a id="${version}" href="${url}">${name}</a></dd>
                `)
                fileExists(version, url, version)
            }
        })
    }
    $('.rst-other-versions').hide();
    $('#rst-current-version-arrow').addClass("fa-rotate-180")

    $("#rst-current-version").click(function () {
        $('#rst-current-version-arrow').toggleClass("fa-rotate-180")
        $('.rst-other-versions').toggle();
    });
}

$(window).resize(function () {
    setVersionSelectorStyle()
});
