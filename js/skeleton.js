// /js/skeleton.js
// Shows a placeholder behind every image until it loads (styles: "Image skeletons" in styles.css).
// Load this in <head> WITHOUT defer, so it is watching before the first image appears.
// It also covers images added later (header/footer partials, blog and newsletter cards).

(function () {
    function start(img) {
        if (!img.getAttribute("src")) return;

        const loaded = img.complete && img.naturalWidth > 0;
        img.classList.remove("img-failed");
        img.classList.toggle("img-skeleton", !loaded);
    }

    function finish(event, failed) {
        const img = event.target;
        if (img.tagName !== "IMG") return;

        img.classList.remove("img-skeleton");
        img.classList.toggle("img-failed", failed);
    }

    // "load" and "error" don't bubble, so listen during the capture phase.
    document.addEventListener("load", (event) => finish(event, false), true);
    document.addEventListener("error", (event) => finish(event, true), true);

    new MutationObserver((mutations) => {
        mutations.forEach((mutation) => {
            if (mutation.type === "attributes") {
                if (mutation.target.tagName === "IMG") start(mutation.target);
                return;
            }

            mutation.addedNodes.forEach((node) => {
                if (node.tagName === "IMG") start(node);
                else if (node.querySelectorAll) node.querySelectorAll("img").forEach(start);
            });
        });
    }).observe(document.documentElement, {
        childList: true,
        subtree: true,
        attributes: true,
        attributeFilter: ["src"],
    });
})();
