/*
** EPITECH PROJECT, 2026
** antman
** File description:
** Built-in primers: sample texts replayed through the model before the
** real data so that small files start with useful statistics
*/

#include "itsy.h"

static const char LYRICS_PRIMER[] =
    "[Verse 1]\nI've been walking down this lonely road all night,\n"
    "Looking for a reason, looking for the light.\n"
    "You said that you would never let me go,\n"
    "But now I'm standing here and I don't know.\n"
    "Every time I close my eyes I see your face,\n"
    "Every little thing reminds me of this place.\n"
    "\n[Chorus]\nOh, oh, oh, I want you to stay,\n"
    "Don't you ever go away, baby, don't go away.\n"
    "Hold me close tonight, hold me in your arms,\n"
    "'Cause I can feel your heart, and it's beating like a drum.\n"
    "Yeah, yeah, yeah, I need you, I love you,\n"
    "Oh baby, baby, we can make it through.\n"
    "\n[Verse 2]\nThe sun goes down and the city comes alive,\n"
    "We're dancing in the street, we're young and we're alive.\n"
    "I remember when we were just kids in the rain,\n"
    "We told each other everything would never change.\n"
    "And if the world should fall, I'll be there for you,\n"
    "There's nothing in this life that I wouldn't do.\n"
    "\n[Bridge]\nSo come on, come on, let me hear you say,\n"
    "Na na na na, hey hey hey!\nEverybody, put your hands up in the air,\n"
    "Woah-oh-oh, I don't care, I just want you there.\n"
    "\n[Chorus]\nOh, oh, oh, I want you to stay,\n"
    "Don't you ever go away, baby, don't go away.\n"
    "\n[Outro]\nOoh, ooh, la la la, mmm, uh-huh, alright,\n"
    "Love me, love me, love me tonight.\n"
    "\nLe soleil se couche et je pense a toi, mon amour, toujours.\n"
    "Quand tu es la, la vie est belle, je t'aime, ne me quitte pas.\n"
    "Y yo te quiero, mi corazon, la noche, siempre, para ti.\n"
    "The time, the day, the world, the night, my life, your love, our dreams,"
    "\nwhat, when, where, why, how, who, that, this, there, their, they, them,"
    "\nwith, from, into, about, over, under, again, never, always, forever,\n"
    "heart, soul, fire, rain, sky, eyes, hands, feel, know, think, believe,\n"
    "gonna, wanna, gotta, ain't, can't, won't, didn't, couldn't, I'm, you're."
    "\n";

static const char HTML_PRIMER[] =
    "<!DOCTYPE html>\n<html lang=\"en\">\n"
    "<head>\n<meta charset=\"utf-8\">\n<meta name=\"viewport\" content=\"width"
    "=device-width, initial-scale=1\">\n<meta name=\"description\" content=\""
    "\">\n<title>Home - Welcome to our website</title>\n"
    "<link rel=\"stylesheet\" type=\"text/css\" href=\"/css/style.css\">\n"
    "<link rel=\"icon\" href=\"/favicon.ico\">\n"
    "<script type=\"text/javascript\" src=\"/js/main.js\"></script>\n"
    "<style>\nbody { margin: 0; padding: 0; font-family: Arial, Helvetica, san"
    "s-serif; }\n.container { width: 100%; max-width: 960px; margin: 0 auto; }"
    "\n</style>\n</head>\n<body class=\"page\">\n"
    "<div id=\"header\" class=\"header\">\n"
    "<nav class=\"navbar\">\n<ul class=\"menu\">\n"
    "<li class=\"menu-item\"><a href=\"/index.html\" title=\"Home\">Home</a></"
    "li>\n<li class=\"menu-item\"><a href=\"/about.html\">About us</a></li>\n"
    "<li class=\"menu-item\"><a href=\"https://www.example.com/contact\">Conta"
    "ct</a></li>\n</ul>\n</nav>\n</div>\n"
    "<div class=\"container\">\n<h1>Title of the page</h1>\n"
    "<h2 class=\"section-title\">Section</h2>\n"
    "<p>This is a paragraph with <strong>bold</strong>, <em>italic</em> and a "
    "<a href=\"#top\">link</a>.</p>\n<p>The quick brown fox jumps over the laz"
    "y dog. For more information, please see the license.</p>\n"
    "<img src=\"/images/logo.png\" alt=\"Logo\" width=\"200\" height=\"100\" /"
    ">\n<br />\n<table border=\"0\" cellpadding=\"0\" cellspacing=\"0\">\n"
    "<tr><th>Name</th><th>Value</th></tr>\n"
    "<tr><td>Item</td><td>&nbsp;&amp;&lt;&gt;&quot;&copy;</td></tr>\n"
    "</table>\n<form action=\"/search\" method=\"post\">\n"
    "<input type=\"text\" name=\"q\" value=\"\" placeholder=\"Search\" />\n"
    "<input type=\"submit\" value=\"Submit\" />\n"
    "<button type=\"button\" onclick=\"return false;\">Click</button>\n"
    "<select name=\"option\"><option value=\"1\" selected=\"selected\">One</op"
    "tion></select>\n</form>\n<span class=\"label\"></span>\n"
    "<!-- end of content -->\n</div>\n<div id=\"footer\" class=\"footer\">\n"
    "<p>&copy; 2024 Company. All rights reserved.</p>\n"
    "</div>\n<script>\ndocument.addEventListener(\"DOMContentLoaded\", functio"
    "n() { var x = document.getElementById(\"header\"); });\n"
    "</script>\n</body>\n</html>\n";

static const char *get_primer(int method, size_t *length)
{
    if (method == METHOD_LYRICS) {
        *length = sizeof(LYRICS_PRIMER) - 1;
        return LYRICS_PRIMER;
    }
    if (method == METHOD_HTML) {
        *length = sizeof(HTML_PRIMER) - 1;
        return HTML_PRIMER;
    }
    *length = 0;
    return "";
}

/*
** Trains the model on the primer without producing any output.
*/
int prime_engine(engine_t *engine, int method, buffer_t *history)
{
    size_t length = 0;
    const char *primer = get_primer(method, &length);
    int status;

    begin_stream(engine, history, STREAM_TEXT);
    engine->coder->training = 1;
    status = code_text(engine, (const uint8_t *)primer, history, length);
    engine->coder->training = 0;
    return status;
}
