# CookieBox - extension to check cookie usage
#### Video Demo:  <URL HERE>
#### Description:

## What is it
This is a Chrome extension that allows the user to check which cookie are tracking them in the website they are browsing (I live in Europe, every time I make a website I have to make it compliant).
The concept is simple, it uses Chrome API to retrieve all active cookies in a web page and display the list in a popup.
Chrome reads and understand how an extension works through a JSON file, manifest.json, in this case I needed permissions to read cookies, obviously, but also for doing browser researches, but later on this. It also request permissions for all urls, and Chrome handles if the user will allow this. This file also give general informations on the extension, like, title, description and logos, and the file it need to read, like the popup.html, where all informations will be showned.

### Functioning
Popup.js is where most of the logic is, first things first, a function retrieve all the cookies that the browser finds in the webpage and, with the result, it calls for another function, this has 2 things to do: first create rows for the table in the HTML file if there are any cookie and then display them.
I wanted for the extension to give the user an idea of what the cookies are doing, so I let the AI help me create a dictionary of commonly used cookies with their name and where they come from, this dictionary is in another .js file with a function that takes the name of the cookie as parameter and loop through the dictionary to find it and show it. Since the dictionary couldn't be extremely long, it does not have all possible variation of cookies, the function considers a full match, a partial match and an unknown result, this way the popup can show the use near the cookie name and it's value.

A function loops through all cookies found and populate the table with with informations but it also generate two <a> link with some icons instead of a text, that serve 2 different purpouses: one generate a custom URL to cookiedatabase.org an organisation with a big db about cookies and their pourposes, so that the user can have a better knowledge about it, the URL is created by using the query used by the website adding the name of the cookie; the second link search the cookie name using the users default search engine. This last part was a bit harder to do, it still uses Chrome API to handle the query chrome.search.query() accept a text as parameter and can open it in a new window; the hard part was handling the click event and passing the informations about the cookie to it. I could not add the query() function to the href of the <a> tag per how it works, so I had to add "data-" attributes to it, data-name, data-purpose and data-partial(in case the cookie name has a generated valuse inside), the event is triggered by click but recognised by the closest() function that returns the element's closest ancestor with the right class name, then retrieves the data from the tag and execute the query based on the purpose of the cookie, if it isn't present in the dictionary then it search the partial value else the full name.

### Style
The style is made with a mix of Bootstrap and custom CSS, it works like a normal website, so the HTML file has the link to Bootstrap and the CSS file inside the <head> tag.
