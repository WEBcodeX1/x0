CREATE SCHEMA integrationtest;

CREATE TABLE integrationtest.list3 (
    id character varying NOT NULL,
    col1 character varying NOT NULL,
    col2 character varying NOT NULL,
    col3 character varying NOT NULL
);

GRANT ALL ON SCHEMA integrationtest TO x0;
GRANT ALL ON TABLE integrationtest.list3 TO x0;

DELETE FROM integrationtest.list3;

INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (1, 'col1-1', 'col2-1', 'col3-1');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (2, 'col1-2', 'col2-2', 'col3-2');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (3, 'col1-3', 'col2-3', 'col3-3');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (4, 'col1-4', 'col2-4', 'col3-4');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (5, 'col1-5', 'col2-5', 'col3-5');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (6, 'col1-6', 'col2-6', 'col3-6');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (7, 'col1-7', 'col2-7', 'col3-7');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (8, 'col1-8', 'col2-8', 'col3-8');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (9, 'col1-9', 'col2-9', 'col3-9');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (10, 'col1-10', 'col2-10', 'col3-10');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (11, 'col1-11', 'col2-11', 'col3-11');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (12, 'col1-12', 'col2-12', 'col3-12');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (13, 'col1-13', 'col2-13', 'col3-13');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (14, 'col1-14', 'col2-14', 'col3-14');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (15, 'col1-15', 'col2-15', 'col3-15');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (16, 'col1-16', 'col2-16', 'col3-16');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (17, 'col1-17', 'col2-17', 'col3-17');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (18, 'col1-18', 'col2-18', 'col3-18');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (19, 'col1-19', 'col2-19', 'col3-19');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (20, 'col1-20', 'col2-20', 'col3-20');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (21, 'col1-21', 'col2-21', 'col3-21');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (22, 'col1-22', 'col2-22', 'col3-22');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (23, 'col1-23', 'col2-23', 'col3-23');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (24, 'col1-24', 'col2-24', 'col3-24');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (25, 'col1-25', 'col2-25', 'col3-25');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (26, 'col1-26', 'col2-26', 'col3-26');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (27, 'col1-27', 'col2-27', 'col3-27');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (28, 'col1-28', 'col2-28', 'col3-28');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (29, 'col1-29', 'col2-29', 'col3-29');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (30, 'col1-30', 'col2-30', 'col3-30');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (31, 'col1-31', 'col2-31', 'col3-31');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (32, 'col1-32', 'col2-32', 'col3-32');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (33, 'col1-33', 'col2-33', 'col3-33');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (34, 'col1-34', 'col2-34', 'col3-34');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (35, 'col1-35', 'col2-35', 'col3-35');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (36, 'col1-36', 'col2-36', 'col3-36');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (37, 'col1-37', 'col2-37', 'col3-37');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (38, 'col1-38', 'col2-38', 'col3-38');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (39, 'col1-39', 'col2-39', 'col3-39');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (40, 'col1-40', 'col2-40', 'col3-40');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (41, 'col1-41', 'col2-41', 'col3-41');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (42, 'col1-42', 'col2-42', 'col3-42');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (43, 'col1-43', 'col2-43', 'col3-43');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (44, 'col1-44', 'col2-44', 'col3-44');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (45, 'col1-45', 'col2-45', 'col3-45');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (46, 'col1-46', 'col2-46', 'col3-46');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (47, 'col1-47', 'col2-47', 'col3-47');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (48, 'col1-48', 'col2-48', 'col3-48');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (49, 'col1-49', 'col2-49', 'col3-49');
INSERT INTO integrationtest.list3 (id, col1, col2, col3) VALUES (50, 'col1-50', 'col2-50', 'col3-50');
