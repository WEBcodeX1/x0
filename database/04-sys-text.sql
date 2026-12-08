INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.DEFAULT', 'error', 'Allgemeiner, systeminterner Fehler.', 'Global, systeminternal error.');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.OVERLAY_CLOSE', 'overlay', 'Fenster schließen', 'Close window');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.DEFAULT', 'error', 'Einige Formularfelder konnten nicht korrekt überprüft werden, diese werden rot umrandet dargestellt.', 'Some formfield values are incorrect, they are marked red.');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.FIELDS_2ITEMS_OR_LENGTH', 'error', 'Beide Felder weisen keinen Inhalt auf', 'Both fields do not contain data');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.USERPASS', 'error', 'Das Passwort muss aus min. 5, max 20 Zeichen bestehen und nur die Zeichen a-zA-Z und die Sonderzeoichen !?_# beinhalten',  'The password must be min. 5, max 20 chars long and consist of the characters a-zA-Z and !?_# only');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.TABLE_EMPTY', 'error', 'Die Tabelle muss mindestens eine Zeile enthalten', 'The table must contain min one row');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.IPv4ADDRESS_OCTET', 'error', 'Eine IPv4 Adresse muss aus 4 Oktett-Werten jeweils getrennt durch einen Punkt bestehen', 'An IPv4 address must contain 4 octets separated by a dot');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.IPv4ADDRESS_INTEGER', 'error', 'Einem Oktett einer IPv4 Adresse muss der Wert 1-255 zugewiesen sein', 'An IPv4 address octet must be between 1 and 255');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.IPv4SUBNET_OCTET', 'error', 'Eine IPv4 Subnet-Maske muss aus 4 Oktett-Werten jeweils getrennt durch einen Punkt bestehen', 'An IPv4 Address must contain 4 octets separated by a dot');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.IPv4SUBNET_BITMASK', 'error', 'Die Subnet-Maske ist inkorrekt', 'The Subnet-Mask is incorrect');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.IP_PORT_EMPTY', 'error', 'Kein Wert angegeben', 'No value given');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.IP_PORT_RANGE', 'error', 'Der Wert des IP tcp/udp Ports muss zwischen 1 und 65535 liegen', 'The value of the IP tcp/udp ports must be between 1 and 65535');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.IPv6ADDRESS_QUADNIBBLE_COUNT', 'error', 'IPv6 Adress-Format fehlerhaft', 'IPv6 Address format invalid');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.IPv6ADDRESS_QUADNIBBLE_SYNTAX', 'error', 'IPv6 Hex-Format fehlerhaft', 'IPv6 hex format invalid');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.DNSNAME_LENGTH', 'error', 'Ein DNS Eintrag muss mindestens 1 Zeichen enthalten', 'A dns record must contain at least 1 character');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.DNSNAME', 'error', 'Ein DNS Eintrag darf nur aus folgenden Zeichen bestehen: a-z, 0-9 und Bindestrich nicht zu Beginn und Ende des Eintrags', 'A dns record may only consist of the following characters: a-z, 0-9 and hyphen not at the end and beginning');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.MIN_VALUE', 'error', 'Der eingegebene Wert muss mindestens den folgenden Wert aufweisen:', 'The entered value must be at least the following value:');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.MAX_VALUE', 'error', 'Der eingegebene Wert darf maximal den folgenden Wert aufweisen:', 'The entered value may not exceed the following value:');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.MINMAX_NAN', 'error', 'Der eingegebene Wert muss numerisch sein', 'The entered value must be numeric');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.MAX_LENGTH', 'error', 'Maximale Länge überschritten', 'Maximum length exceeded');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.DATE_INTERNATIONAL_FORMAT', 'error', 'Internationales Datumsformat (JJJJ-MM-TT) fehlerhaft', 'International date format wrong (YYYY-MM-DD)');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.DATE_GERMAN_FORMAT', 'error', 'Deutsches Datumsformat (TT.MM.JJJJ) fehlerhaft', 'German date format wrong (DD.MM.YYYY)');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.FORMVALIDATE.DATE_GLOBAL_INVALIDDATE', 'error', 'Datum liegt außerhalb des Gültigkeits-Bereich', 'Date is outside the validity range');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.BUTTON.EMPTY_TEXT', 'button', '', '');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.BUTTON.DYNRADIO_ADD', 'button', 'Hinzufügen', 'Add');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.BUTTON.DYNRADIO_REMOVE', 'button', 'Entfernen', 'Remove');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.BUTTON.LANGUAGE_SWITCH', 'button', 'Sprache umstellen', 'Set language');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.TABLE.MAX_ROW_COUNT', 'error', 'Maximalanzahl Tabellen-Zeilen erlaubt:', 'Maximum table-row count allowed:');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.TABLE.COLUMN_DOUBLE_ENTRY', 'error', 'Doppelte Einträge sind nicht erlaubt in Spalte:', 'Double entries are not allowed in column:');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.TABLE.EMPTY_COLUMN_VALUE', 'error', 'Leere Einträge sind nicht erlaubt in Spalte:', 'Empty values are not allowed in column:');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.ERROR.DYNRADIOLIST.MAX_ENTRIES', 'error', 'Maximale Anzahl Einträge erreicht.', 'Maximum entries reached.');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.PROCESS_DATA', 'notify-indicator', 'Daten werden verarbeitet.', 'Data is currently processed.');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.SEND_SERVER', 'notify-indicator', 'Die Daten werden zum Server gesendet und verarbeitet.', 'The data is currently sent to the server.');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.TITLE_CLOSE', 'notify-indicator', 'Notifikation schließen', 'Close notification');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.SUCCESS', 'notify-indicator', 'Die durchgeführte Aktion war erfolgreich:', 'The server action was successful:');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.ERROR', 'notify-indicator', 'Bei der Aktion ist ein Fehler aufgetreten:', 'The server action was unsuccessful:');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.SYSTEMERROR', 'notify-indicator', 'Es is ein Systemfehler aufgetreten.', 'A system error has occured.');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.SYSTEMMSG', 'notify-indicator', 'Systemnachricht.', 'System Message event received.');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.ACTIONPENDING', 'notify-indicator', 'Vorgang in Bearbeitung.', 'System Message event received.');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.NOTIFYINDICATOR.NETEVENT', 'notify-indicator', 'Netzwerk Event empfangen.', 'Network event received.');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.FILEUPLOAD.BUTTON', 'button', 'Upload Prozess starten', 'Start Upload');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.FILEUPLOAD.STATUS.WAITING', 'text', 'Warten', 'Waiting');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.FILEUPLOAD.STATUS.FAILED', 'text', 'Fehler', 'Error');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.FILEUPLOAD.STATUS.SUCCESS', 'text', 'Erfolg', 'Success');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.PAGINATION.PAGE_DESCRIPTION', 'nav-text', 'Seite', 'Page');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.PAGINATION.BUTTON_LEFT', 'button', 'Nav links', 'Nav left');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.SYS.PAGINATION.BUTTON_RIGHT', 'button', 'Nav rechts', 'Nav right');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.CONTEXTMENU.HEADER', 'ctxt-menu-header', 'Context Menü', 'Context Menu');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.CONTEXTMENU.METHOD.REMOVE', 'ctxt-menu', 'Entfernen', 'Remove');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.CONTEXTMENU.METHOD.DELETE', 'ctxt-menu', 'Löschen', 'Delete');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.CONTEXTMENU.METHOD.EDIT', 'ctxt-menu', 'Bearbeiten', 'Edit');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.CONTEXTMENU.METHOD.RESET', 'ctxt-menu', 'Reset', 'Reset');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.CONTEXTMENU.METHOD.DETAILVIEW', 'ctxt-menu', 'Detail-Ansicht', 'Detail View');

INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.FORM.GLOBAL.PULLDOWN.YES', 'pulldown-option', 'Ja', 'Yes');
INSERT INTO webui.text (id, "group", value_de, value_en) VALUES ('TXT.FORM.GLOBAL.PULLDOWN.NO', 'pulldown-option', 'Nein', 'No');
